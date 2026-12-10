// Testes da solução aleatória e do movimento de troca.
// Rodar com: make teste
#include <iostream>
#include <map>
#include <string>

#include "aleatoria.hpp"
#include "avaliacao.hpp"
#include "movimento.hpp"

static int falhas = 0;

static void confere(bool ok, const std::string& caso) {
    std::cout << (ok ? "[ok]    " : "[FALHA] ") << caso << "\n";
    if (!ok) ++falhas;
}

int main() {
    // Instância pequena: 2 dias x 3 horários, 2 professores, 2 turmas.
    //   professor 0: 3 aulas para a turma 0 e 2 para a turma 1
    //   professor 1: 1 aula para a turma 1
    Instancia I;
    I.D = 2; I.H = 3; I.P = 6;
    I.nProf = 2; I.nTurmas = 2;
    I.nomeProf = {"P0", "P1"};
    I.nomeTurma = {"A", "B"};
    I.eventos.resize(3);
    I.eventos[0].prof = 0; I.eventos[0].turma = 0; I.eventos[0].duracao = 3;
    I.eventos[1].prof = 0; I.eventos[1].turma = 1; I.eventos[1].duracao = 2;
    I.eventos[2].prof = 1; I.eventos[2].turma = 1; I.eventos[2].duracao = 1;
    I.eventoDe = {{0, 1}, {-1, 2}};
    I.diasProf = {2, 1};

    // 1) A solução aleatória sempre tem todas as aulas, nos lugares certos.
    {
        bool ok = true;
        for (unsigned semente = 0; semente < 200; ++semente) {
            std::mt19937 rng(semente);
            ok = ok && solucaoConsistente(I, solucaoAleatoria(I, rng));
        }
        confere(ok, "solucaoAleatoria: 200 sementes, sempre consistente");
    }

    // 2) Movimentos mudam o quadro, mantêm a consistência e se desfazem sozinhos.
    {
        std::mt19937 rng(1);
        Solucao S = solucaoAleatoria(I, rng);
        bool consistente = true, mudou = true, desfez = true, ordenado = true;
        for (int i = 0; i < 2000; ++i) {
            Solucao antes = S;
            Movimento m;
            if (!sortearMovimento(I, S, rng, m)) { consistente = false; break; }
            ordenado = ordenado && m.k1 < m.k2;
            aplicar(S, m);
            consistente = consistente && solucaoConsistente(I, S);
            mudou = mudou && (S.M != antes.M);
            aplicar(S, m);                       // desfaz
            desfez = desfez && (S.M == antes.M);
            aplicar(S, m);                       // reaplica e segue a caminhada
        }
        confere(consistente, "movimento: 2000 trocas seguidas, quadro sempre consistente");
        confere(mudou, "movimento: toda troca sorteada muda o quadro");
        confere(desfez, "movimento: aplicar duas vezes volta ao quadro original");
        confere(ordenado, "movimento: sempre k1 < k2");
    }

    // 3) Tamanho e uniformidade da vizinhança.
    //    Um professor com a linha [A A A B B .]: são C(6,2) = 15 pares de horários,
    //    menos 3 pares (A,A) e 1 par (B,B) = 11 trocas que mudam o quadro.
    {
        Instancia J = I;
        J.nProf = 1;
        J.nomeProf = {"P0"};
        J.eventos.resize(2);
        J.eventoDe = {{0, 1}};
        J.diasProf = {2};
        Solucao S(J);
        S.M[0] = {0, 0, 0, 1, 1, LIVRE};

        std::mt19937 rng(42);
        std::map<std::pair<int, int>, int> contagem;
        const int N = 22000;
        for (int i = 0; i < N; ++i) {
            Movimento m;
            sortearMovimento(J, S, rng, m);
            ++contagem[{m.k1, m.k2}];
        }
        confere(contagem.size() == 11, "vizinhança: 11 movimentos distintos para [A A A B B .]");

        bool uniforme = true;
        for (auto& par : contagem)
            if (par.second < 0.9 * N / 11 || par.second > 1.1 * N / 11) uniforme = false;
        confere(uniforme, "vizinhança: cada movimento sai com frequência ~1/11 (tolerância 10%)");
    }

    std::cout << (falhas == 0 ? "\nTodos os testes passaram.\n" : "\nHá testes falhando.\n");
    return falhas == 0 ? 0 : 1;
}
