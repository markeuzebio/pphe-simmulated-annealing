#pragma once
#include <string>
#include <vector>

// Um evento = o conjunto de aulas semanais de um professor para uma turma
// (por exemplo, "T1-S1": o professor T1 dá 3 aulas por semana para a turma S1).
struct Evento {
    std::string id;     // ex.: "T1-S1"
    int prof = -1;      // índice do professor
    int turma = -1;     // índice da turma
    int duracao = 0;    // nº de aulas por semana
    int duplas = -1;    // nº de aulas geminadas (duplas) desejado; -1 = sem preferência
};

// Pesos da função de avaliação.
struct Pesos {
    // Qualidade (h): lidos da própria instância.
    int dias = 0;       // professor indo à escola em nº de dias diferente do desejado
    int janelas = 0;    // janelas na agenda do professor
    int duplas = 0;     // aulas geminadas não atendidas

    // Inviabilidade (g): a instância só diz "obrigatória", sem peso útil.
    // Usamos os valores do artigo (PS e PL), bem maiores que os de qualidade.
    int choque = 40;    // turma com dois professores no mesmo horário
    int limite = 25;    // matéria da turma com mais de um bloco no dia (quebra ou mais de 2 aulas)
};

struct Instancia {
    std::string nome;

    // Horários: t = dia * H + hora (0 a P-1), em ordem de segunda a sexta.
    int D = 0;          // dias da semana
    int H = 0;          // horários por dia
    int P = 0;          // horários semanais (D * H)

    int nProf = 0;
    int nTurmas = 0;
    std::vector<std::string> nomeProf;
    std::vector<std::string> nomeTurma;

    std::vector<Evento> eventos;
    std::vector<std::vector<int>> eventoDe;   // eventoDe[p][c] = índice do evento (prof p, turma c), ou -1

    std::vector<int> diasProf;    // nº exato de dias que cada professor deve ir à escola
    std::vector<int> cargaProf;   // total de aulas semanais de cada professor
    std::vector<int> cargaTurma;  // total de aulas semanais de cada turma (deve ser P)

    Pesos pesos;
};

// Lê uma instância XHSTT. Lança std::runtime_error se o arquivo for inválido.
Instancia carregarInstancia(const std::string& arquivo);

void imprimirResumo(const Instancia& I);
