#include "aleatoria.hpp"

#include <algorithm>
#include <numeric>

Solucao solucaoAleatoria(const Instancia& I, std::mt19937& rng) {
    Solucao S(I);

    std::vector<int> horarios(I.P);
    std::iota(horarios.begin(), horarios.end(), 0);   // 0, 1, ..., P-1

    for (int p = 0; p < I.nProf; ++p) {
        // Lista das aulas do professor: a turma c aparece `duracao` vezes.
        std::vector<int> aulas;
        for (int c = 0; c < I.nTurmas; ++c) {
            int e = I.eventoDe[p][c];
            if (e >= 0) aulas.insert(aulas.end(), I.eventos[e].duracao, c);
        }

        // Embaralha os horários e usa os primeiros: cada aula cai num horário diferente.
        std::shuffle(horarios.begin(), horarios.end(), rng);
        for (size_t k = 0; k < aulas.size(); ++k) S.M[p][horarios[k]] = aulas[k];
    }
    return S;
}
