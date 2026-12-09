#include "instancia.hpp"

#include <algorithm>
#include <iostream>
#include <map>
#include <stdexcept>

#include "xml.hpp"

namespace {

int inteiro(const NoXML& no) { return std::stoi(no.texto); }

int pesoDe(const NoXML& restricao) { return inteiro(restricao.exigir("Weight")); }

}  // namespace

Instancia carregarInstancia(const std::string& arquivo) {
    NoXML raiz = lerArquivoXML(arquivo);
    const NoXML& inst = raiz.caminho({"Instances", "Instance"});

    Instancia I;
    I.nome = inst.atributo("Id");

    // ---------- Horários ----------
    const NoXML& tempos = inst.exigir("Times");
    std::vector<std::string> dias;
    for (const NoXML* d : tempos.exigir("TimeGroups").filhosDe("Day"))
        dias.push_back(d->atributo("Id"));
    std::vector<const NoXML*> horarios = tempos.filhosDe("Time");

    I.D = static_cast<int>(dias.size());
    I.P = static_cast<int>(horarios.size());
    if (I.D == 0 || I.P % I.D != 0)
        throw std::runtime_error("Horários incompatíveis com o nº de dias");
    I.H = I.P / I.D;

    // Confere que os horários estão em ordem (dia 0: 0..H-1, dia 1: H..2H-1, ...),
    // pois o resto do código usa t = dia * H + hora.
    for (int t = 0; t < I.P; ++t) {
        if (horarios[t]->exigir("Day").atributo("Reference") != dias[t / I.H])
            throw std::runtime_error("Horários fora de ordem em " + horarios[t]->atributo("Id"));
    }

    // ---------- Recursos (professores e turmas) ----------
    std::map<std::string, int> idxProf, idxTurma;
    for (const NoXML* r : inst.exigir("Resources").filhosDe("Resource")) {
        std::string tipo = r->exigir("ResourceType").atributo("Reference");
        std::string id = r->atributo("Id");
        if (tipo == "Teacher") {
            idxProf[id] = I.nProf++;
            I.nomeProf.push_back(id);
        } else if (tipo == "Class") {
            idxTurma[id] = I.nTurmas++;
            I.nomeTurma.push_back(id);
        }
    }

    // ---------- Eventos ----------
    std::map<std::string, int> idxEventoDoCurso;   // "gr_T1-S1" -> índice do evento
    for (const NoXML* e : inst.exigir("Events").filhosDe("Event")) {
        Evento ev;
        ev.id = e->atributo("Id");
        ev.duracao = inteiro(e->exigir("Duration"));
        for (const NoXML* r : e->exigir("Resources").filhosDe("Resource")) {
            const std::string papel = r->exigir("Role").texto;
            const std::string ref = r->atributo("Reference");
            if (papel == "Teacher") ev.prof = idxProf.at(ref);
            else if (papel == "Class") ev.turma = idxTurma.at(ref);
        }
        if (ev.prof < 0 || ev.turma < 0)
            throw std::runtime_error("Evento " + ev.id + " sem professor ou sem turma");
        idxEventoDoCurso[e->exigir("Course").atributo("Reference")] =
            static_cast<int>(I.eventos.size());
        I.eventos.push_back(ev);
    }

    // Índice (professor, turma) -> evento. Cada par deve ter no máximo um evento,
    // pois a célula M[p][t] da solução só guarda a turma, não o evento.
    I.eventoDe.assign(I.nProf, std::vector<int>(I.nTurmas, -1));
    for (int e = 0; e < static_cast<int>(I.eventos.size()); ++e) {
        int& slot = I.eventoDe[I.eventos[e].prof][I.eventos[e].turma];
        if (slot >= 0) throw std::runtime_error("Dois eventos para o mesmo professor e turma: " + I.eventos[e].id);
        slot = e;
    }

    // ---------- Restrições ----------
    I.diasProf.assign(I.nProf, -1);
    for (const NoXML& c : inst.exigir("Constraints").filhos) {
        if (c.nome == "ClusterBusyTimesConstraint") {
            // "o professor deve ir à escola exatamente k dias"
            int mn = inteiro(c.exigir("Minimum")), mx = inteiro(c.exigir("Maximum"));
            if (mn != mx) throw std::runtime_error("ClusterBusyTimes com min != max não é suportado");
            I.pesos.dias = pesoDe(c);
            for (const NoXML* r : c.caminho({"AppliesTo", "Resources"}).filhosDe("Resource"))
                I.diasProf[idxProf.at(r->atributo("Reference"))] = mn;

        } else if (c.nome == "LimitIdleTimesConstraint") {
            // "nenhuma janela na agenda dos professores"
            I.pesos.janelas = pesoDe(c);

        } else if (c.nome == "DistributeSplitEventsConstraint") {
            // "o evento deve ter exatamente k aulas geminadas"
            if (inteiro(c.exigir("Duration")) != 2)
                throw std::runtime_error("DistributeSplitEvents com duração != 2 não é suportado");
            int mn = inteiro(c.exigir("Minimum")), mx = inteiro(c.exigir("Maximum"));
            if (mn != mx) throw std::runtime_error("DistributeSplitEvents com min != max não é suportado");
            I.pesos.duplas = pesoDe(c);
            for (const NoXML* g : c.caminho({"AppliesTo", "EventGroups"}).filhosDe("EventGroup"))
                I.eventos[idxEventoDoCurso.at(g->atributo("Reference"))].duplas = mn;
        }
        // As demais restrições (AvoidClashes, AssignTime, SpreadEvents, SplitEvents,
        // PreferTimes) são tratadas pela própria representação da solução; veja o resumo.
    }

    // ---------- Cargas e validações ----------
    I.cargaProf.assign(I.nProf, 0);
    I.cargaTurma.assign(I.nTurmas, 0);
    for (const Evento& ev : I.eventos) {
        I.cargaProf[ev.prof] += ev.duracao;
        I.cargaTurma[ev.turma] += ev.duracao;
    }
    for (int t = 0; t < I.nTurmas; ++t)
        if (I.cargaTurma[t] != I.P)
            throw std::runtime_error("Turma " + I.nomeTurma[t] + " não tem exatamente P aulas");
    for (int p = 0; p < I.nProf; ++p) {
        if (I.cargaProf[p] > I.P)
            throw std::runtime_error("Professor " + I.nomeProf[p] + " com carga maior que P");
        if (I.diasProf[p] < 0)
            std::cerr << "Aviso: professor " << I.nomeProf[p] << " sem número de dias definido\n";
    }
    for (const Evento& ev : I.eventos)
        if (ev.duplas >= 0 && 2 * ev.duplas > ev.duracao)
            std::cerr << "Aviso: evento " << ev.id << " pede mais duplas do que cabe na duração\n";

    return I;
}

void imprimirResumo(const Instancia& I) {
    std::cout << "Instância: " << I.nome << "\n"
              << "Horários: " << I.D << " dias x " << I.H << " = " << I.P << " por semana\n"
              << "Professores: " << I.nProf << " | Turmas: " << I.nTurmas
              << " | Eventos: " << I.eventos.size() << "\n"
              << "Pesos: dias=" << I.pesos.dias << " janelas=" << I.pesos.janelas
              << " duplas=" << I.pesos.duplas << "\n";

    int totalAulas = 0, comPref = 0, totalDuplas = 0;
    for (const Evento& ev : I.eventos) {
        totalAulas += ev.duracao;
        if (ev.duplas >= 0) { ++comPref; totalDuplas += ev.duplas; }
    }
    std::cout << "Aulas por semana: " << totalAulas << "\n"
              << "Eventos com nº de duplas definido: " << comPref
              << " (total de duplas desejadas: " << totalDuplas << ")\n\n";

    std::cout << "Professor  carga  dias\n";
    for (int p = 0; p < I.nProf; ++p)
        std::cout << "  " << I.nomeProf[p] << "\t     " << I.cargaProf[p] << "     " << I.diasProf[p] << "\n";
}
