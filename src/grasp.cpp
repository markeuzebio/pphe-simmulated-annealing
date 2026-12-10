#include "grasp.hpp"

#include <climits>

#include "avaliacao.hpp"

Solucao construirGRASP(const Instancia& I, double alpha, std::mt19937& rng) {
    Solucao S(I);

    // Aulas de cada evento que ainda faltam alocar, e total geral.
    std::vector<int> restantes(I.eventos.size());
    int faltam = 0;
    for (size_t e = 0; e < I.eventos.size(); ++e) {
        restantes[e] = I.eventos[e].duracao;
        faltam += restantes[e];
    }

    // turmaOcupada[c][t] = 1 se a turma c já tem aula alocada no horário t.
    std::vector<std::vector<char>> turmaOcupada(I.nTurmas, std::vector<char>(I.P, 0));

    std::vector<int> folga(I.eventos.size());
    std::vector<int> candidatos, lrc, melhores;

    while (faltam > 0) {
        // ---- (1) Lista de candidatos e função gulosa (recalculada a cada passo) ----
        // folga(e) = horários em que professor e turma estão livres ao mesmo tempo
        //            - aulas do evento que ainda faltam alocar.
        // Quanto menor a folga, mais difícil é alocar o evento (equivale aos
        // "horários críticos" do artigo, que também são atualizados a cada aula).
        candidatos.clear();
        int fmin = INT_MAX, fmax = INT_MIN;
        for (size_t e = 0; e < I.eventos.size(); ++e) {
            if (restantes[e] == 0) continue;
            int p = I.eventos[e].prof, c = I.eventos[e].turma;
            int livres = 0;
            for (int t = 0; t < I.P; ++t)
                if (S.M[p][t] == LIVRE && !turmaOcupada[c][t]) ++livres;
            folga[e] = livres - restantes[e];
            candidatos.push_back(static_cast<int>(e));
            if (folga[e] < fmin) fmin = folga[e];
            if (folga[e] > fmax) fmax = folga[e];
        }

        // ---- (2) Lista restrita de candidatos (LRC) ----
        double limite = fmin + alpha * (fmax - fmin);
        lrc.clear();
        for (int e : candidatos)
            if (folga[e] <= limite) lrc.push_back(e);

        // ---- (3) Sorteio de um evento da LRC ----
        int e = lrc[std::uniform_int_distribution<int>(0, static_cast<int>(lrc.size()) - 1)(rng)];
        int p = I.eventos[e].prof, c = I.eventos[e].turma;

        // ---- (4) Escolha do horário: o que deixa o quadro parcial com menor f ----
        // Testa cada horário livre do professor: coloca a aula, avalia, desfaz.
        int melhorF = INT_MAX;
        melhores.clear();
        for (int t = 0; t < I.P; ++t) {
            if (S.M[p][t] != LIVRE) continue;
            S.M[p][t] = c;
            int f = avaliar(I, S).f;
            S.M[p][t] = LIVRE;
            if (f < melhorF) { melhorF = f; melhores.clear(); }
            if (f == melhorF) melhores.push_back(t);
        }
        int t = melhores[std::uniform_int_distribution<int>(0, static_cast<int>(melhores.size()) - 1)(rng)];

        S.M[p][t] = c;
        turmaOcupada[c][t] = 1;
        --restantes[e];
        --faltam;
    }
    return S;
}
