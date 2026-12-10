#pragma once
#include <random>

#include "instancia.hpp"
#include "solucao.hpp"

// Solução inicial aleatória (usada no baseline ASA, equivalente ao ABT do artigo).
// Para cada professor, embaralha suas aulas em horários distintos da semana.
// O quadro é consistente (todas as aulas alocadas), mas com muitos choques de turma.
Solucao solucaoAleatoria(const Instancia& I, std::mt19937& rng);
