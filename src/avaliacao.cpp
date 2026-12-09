#include "avaliacao.hpp"

#include <algorithm>
#include <cstdlib>
#include <iostream>

Avaliacao avaliar(const Instancia& I, const Solucao& S) {
    Avaliacao A;

    // ---- (1) Choques: turma com mais de um professor no mesmo horário ----
    // Como cada turma tem exatamente P aulas, cada choque deixa um horário
    // vazio em outro ponto; contamos só o choque para não contar duas vezes.
    std::vector<int> cont(I.nTurmas);
    for (int t = 0; t < I.P; ++t) {
        std::fill(cont.begin(), cont.end(), 0);
        for (int p = 0; p < I.nProf; ++p)
            if (S.M[p][t] != LIVRE) ++cont[S.M[p][t]];
        for (int c = 0; c < I.nTurmas; ++c)
            if (cont[c] > 1) A.choques += cont[c] - 1;
    }

    // ---- (2) Medidas que dependem da agenda de cada professor ----
    std::vector<int> blocos(I.nTurmas);        // blocos da turma c no dia corrente
    std::vector<int> duplasFeitas(I.nTurmas);  // duplas da turma c na semana
    for (int p = 0; p < I.nProf; ++p) {
        std::fill(duplasFeitas.begin(), duplasFeitas.end(), 0);
        int diasUsados = 0;

        for (int d = 0; d < I.D; ++d) {
            std::fill(blocos.begin(), blocos.end(), 0);
            int primeira = -1, ultima = -1, aulas = 0;

            // Percorre o dia separando "sequências": aulas seguidas para a mesma turma.
            int hr = 0;
            while (hr < I.H) {
                int c = S.M[p][d * I.H + hr];
                if (c == LIVRE) { ++hr; continue; }

                int fim = hr;
                while (fim + 1 < I.H && S.M[p][d * I.H + fim + 1] == c) ++fim;
                int L = fim - hr + 1;            // tamanho da sequência

                blocos[c] += (L + 1) / 2;        // blocos de até 2 aulas necessários
                duplasFeitas[c] += L / 2;        // duplas que cabem na sequência
                aulas += L;
                if (primeira < 0) primeira = hr;
                ultima = fim;
                hr = fim + 1;
            }

            // Espalhamento: mais de um bloco da mesma matéria no dia é violação.
            for (int c = 0; c < I.nTurmas; ++c)
                if (blocos[c] > 1) A.espalhamento += blocos[c] - 1;

            if (aulas > 0) {
                ++diasUsados;
                A.janelas += (ultima - primeira + 1) - aulas;
            }
        }

        if (I.diasProf[p] >= 0) A.dias += std::abs(diasUsados - I.diasProf[p]);

        for (int c = 0; c < I.nTurmas; ++c) {
            int e = I.eventoDe[p][c];
            if (e >= 0 && I.eventos[e].duplas >= 0)
                A.duplas += std::abs(I.eventos[e].duplas - duplasFeitas[c]);
        }
    }

    // ---- (3) Totais ponderados ----
    A.g = I.pesos.choque * A.choques + I.pesos.limite * A.espalhamento;
    A.h = I.pesos.dias * A.dias + I.pesos.janelas * A.janelas + I.pesos.duplas * A.duplas;
    A.f = A.g + A.h;
    return A;
}

void imprimirAvaliacao(const Avaliacao& A) {
    std::cout << "choques=" << A.choques << " espalhamento=" << A.espalhamento
              << " | dias=" << A.dias << " janelas=" << A.janelas << " duplas=" << A.duplas << "\n"
              << "g=" << A.g << " h=" << A.h << " f=" << A.f
              << (A.viavel() ? "  (viável)" : "  (inviável)") << "\n";
}
