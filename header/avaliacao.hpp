#pragma once
#include "instancia.hpp"
#include "solucao.hpp"

// Resultado da avaliação de um quadro, com as contagens brutas de cada medida
// e os totais ponderados. A função de avaliação é f = g + h (minimizar).
struct Avaliacao {
    // Contagens (sem peso)
    int choques = 0;        // aulas "a mais" de turma no mesmo horário (dois professores na mesma turma)
    int espalhamento = 0;   // para cada (professor, turma, dia): nº de blocos além do primeiro
    int dias = 0;           // soma de |dias em que o professor vem - dias desejados|
    int janelas = 0;        // horários livres entre a primeira e a última aula do dia do professor
    int duplas = 0;         // soma de |duplas desejadas - duplas realizadas| por evento

    // Totais ponderados
    int g = 0;              // inviabilidade: choques e espalhamento
    int h = 0;              // qualidade: dias, janelas e duplas
    int f = 0;              // g + h

    bool viavel() const { return g == 0; }
};

// Avalia o quadro do zero (O(nProf * P)); a versão incremental virá depois.
Avaliacao avaliar(const Instancia& I, const Solucao& S);

void imprimirAvaliacao(const Avaliacao& A);
