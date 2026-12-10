#pragma once
#include <random>
#include <utility>

#include "instancia.hpp"
#include "solucao.hpp"

// Movimento <i, k1, k2> da seção 4.3 do artigo: na linha do professor p, troca o
// conteúdo dos horários k1 e k2. Pode trocar duas aulas (de turmas diferentes) ou
// uma aula com um horário livre (figura 6 do artigo).
struct Movimento {
    int p = -1;
    int k1 = -1;
    int k2 = -1;
};

// Aplica o movimento. Como é uma troca, aplicar o mesmo movimento outra vez o desfaz.
inline void aplicar(Solucao& S, const Movimento& m) {
    std::swap(S.M[m.p][m.k1], S.M[m.p][m.k2]);
}

// Sorteia um movimento da vizinhança N(S), todos com a mesma probabilidade.
// Só vale trocar horários de conteúdo diferente (trocar duas aulas da mesma turma,
// ou dois horários livres, não mudaria o quadro). Devolve k1 < k2.
// Devolve false se não achar nenhum (praticamente impossível nestas instâncias).
bool sortearMovimento(const Instancia& I, const Solucao& S, std::mt19937& rng, Movimento& m);
