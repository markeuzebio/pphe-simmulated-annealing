#include "solucao.hpp"

#include <iomanip>
#include <iostream>

bool solucaoConsistente(const Instancia& I, const Solucao& S) {
    if (static_cast<int>(S.M.size()) != I.nProf) return false;

    std::vector<std::vector<int>> cont(I.nProf, std::vector<int>(I.nTurmas, 0));
    for (int p = 0; p < I.nProf; ++p) {
        if (static_cast<int>(S.M[p].size()) != I.P) return false;
        for (int t = 0; t < I.P; ++t) {
            int c = S.M[p][t];
            if (c == LIVRE) continue;
            if (c < 0 || c >= I.nTurmas) return false;
            ++cont[p][c];
        }
    }
    for (int p = 0; p < I.nProf; ++p)
        for (int c = 0; c < I.nTurmas; ++c) {
            int e = I.eventoDe[p][c];
            int esperado = (e >= 0) ? I.eventos[e].duracao : 0;
            if (cont[p][c] != esperado) return false;
        }
    return true;
}

void imprimirQuadro(const Instancia& I, const Solucao& S) {
    std::cout << std::setw(5) << "";
    for (int t = 0; t < I.P; ++t) {
        if (t % I.H == 0) std::cout << " |";
        std::cout << std::setw(3) << t % I.H;
    }
    std::cout << "\n";
    for (int p = 0; p < I.nProf; ++p) {
        std::cout << std::setw(5) << I.nomeProf[p];
        for (int t = 0; t < I.P; ++t) {
            if (t % I.H == 0) std::cout << " |";
            if (S.M[p][t] == LIVRE) std::cout << std::setw(3) << '.';
            else std::cout << std::setw(3) << S.M[p][t];
        }
        std::cout << "\n";
    }
}
