#pragma once
#include <vector>

#include "instancia.hpp"

constexpr int LIVRE = -1;   // professor sem aula naquele horário (o "X" do artigo)

// Quadro de horários (figura 5 do artigo): linhas = professores, colunas = horários.
// M[p][t] = índice da turma que o professor p atende no horário t, ou LIVRE.
// Horário t = dia * H + hora (mesma convenção da Instancia).
struct Solucao {
    std::vector<std::vector<int>> M;

    Solucao() = default;
    explicit Solucao(const Instancia& I) : M(I.nProf, std::vector<int>(I.P, LIVRE)) {}
};

// Confere se o quadro tem exatamente `duracao` aulas para cada (professor, turma)
// e nenhuma aula para pares sem evento. Útil para testar o construtor e os movimentos.
bool solucaoConsistente(const Instancia& I, const Solucao& S);

// Imprime o quadro no estilo da figura 8 do artigo (turma em cada célula, '.' = livre).
void imprimirQuadro(const Instancia& I, const Solucao& S);
