#include "movimento.hpp"

#include <algorithm>

bool sortearMovimento(const Instancia& I, const Solucao& S, std::mt19937& rng, Movimento& m) {
    std::uniform_int_distribution<int> sorteiaProf(0, I.nProf - 1);
    std::uniform_int_distribution<int> sorteiaHorario(0, I.P - 1);

    // Sorteia (professor, horário, horário) e descarta os inválidos. Como todos os
    // trios têm a mesma chance, os válidos também ficam com a mesma chance.
    for (int tentativa = 0; tentativa < 10000; ++tentativa) {
        int p = sorteiaProf(rng);
        int k1 = sorteiaHorario(rng);
        int k2 = sorteiaHorario(rng);
        if (k1 == k2 || S.M[p][k1] == S.M[p][k2]) continue;
        m.p = p;
        m.k1 = std::min(k1, k2);
        m.k2 = std::max(k1, k2);
        return true;
    }
    return false;
}
