#pragma once
#include <random>

#include "instancia.hpp"
#include "solucao.hpp"

// Fase de construção do GRASP (seção 4.4 do artigo).
// Aloca todas as aulas, uma por vez, e devolve um quadro completo (consistente),
// que pode ter inviabilidades (choques de turma).
//   alpha = 0 -> puramente guloso;  alpha = 1 -> puramente aleatório.
Solucao construirGRASP(const Instancia& I, double alpha, std::mt19937& rng);
