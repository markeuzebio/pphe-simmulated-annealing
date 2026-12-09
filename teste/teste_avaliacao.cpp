// Testes da função de avaliação com casos pequenos, conferidos à mão.
// Rodar com: make teste
#include <iostream>
#include <string>

#include "avaliacao.hpp"

static int falhas = 0;

static void confere(const std::string& caso, const Avaliacao& A, int choques, int espalhamento,
                    int dias, int janelas, int duplas) {
    bool ok = A.choques == choques && A.espalhamento == espalhamento && A.dias == dias &&
              A.janelas == janelas && A.duplas == duplas;
    std::cout << (ok ? "[ok]    " : "[FALHA] ") << caso << "\n";
    if (!ok) {
        ++falhas;
        std::cout << "   esperado: choques=" << choques << " esp=" << espalhamento << " dias=" << dias
                  << " janelas=" << janelas << " duplas=" << duplas << "\n   obtido:   ";
        imprimirAvaliacao(A);
    }
}

int main() {
    // Instância mínima: 1 dia de 5 horários, 2 professores, 2 turmas.
    //  - professor 0 dá aula para a turma 0 (evento 0, deseja 1 dupla)
    //  - professor 1 dá aula para a turma 1 (evento 1, sem preferência de duplas)
    //  - cada professor deve ir 1 dia
    Instancia I;
    I.D = 1; I.H = 5; I.P = 5;
    I.nProf = 2; I.nTurmas = 2;
    I.nomeProf = {"P0", "P1"};
    I.nomeTurma = {"A", "B"};
    I.eventos.resize(2);
    I.eventos[0].prof = 0; I.eventos[0].turma = 0; I.eventos[0].duplas = 1;
    I.eventos[1].prof = 1; I.eventos[1].turma = 1; I.eventos[1].duplas = -1;
    I.eventoDe = {{0, -1}, {-1, 1}};
    I.diasProf = {1, 1};
    I.pesos.dias = 9; I.pesos.janelas = 3; I.pesos.duplas = 1;   // choque=40, limite=25 (padrão)

    auto quadro = [&](std::vector<int> linha0, std::vector<int> linha1 = {1, -1, -1, -1, -1}) {
        Solucao S(I);
        S.M[0] = linha0;
        S.M[1] = linha1;
        return avaliar(I, S);
    };

    //                                 choq esp dias jan dup
    confere("dupla perfeita (A A . . .)",          quadro({0, 0, -1, -1, -1}), 0, 0, 0, 0, 0);
    confere("duas aulas separadas (A . A . .)",    quadro({0, -1, 0, -1, -1}), 0, 1, 0, 1, 1);
    confere("tres seguidas (A A A . .)",           quadro({0, 0, 0, -1, -1}), 0, 1, 0, 0, 0);
    confere("quatro seguidas (A A A A .)",         quadro({0, 0, 0, 0, -1}),  0, 1, 0, 0, 1);
    confere("duas turmas, duplas (A A B B .)",     quadro({0, 0, 1, 1, -1}),  0, 0, 0, 0, 0);
    confere("professor sem aula (dia a menos)",    quadro({-1, -1, -1, -1, -1}), 0, 0, 1, 0, 1);

    // Choque: P0 e P1 atendem a mesma turma (0) no horário 0.
    confere("choque de turma", quadro({0, -1, -1, -1, -1}, {0, -1, -1, -1, -1}), 1, 0, 0, 0, 1);

    // Ponderação: "duas aulas separadas" => g = 25*1, h = 3*1 (janela) + 1*1 (dupla)
    Avaliacao A = quadro({0, -1, 0, -1, -1});
    bool pesosOk = (A.g == 25 && A.h == 4 && A.f == 29);
    std::cout << (pesosOk ? "[ok]    " : "[FALHA] ") << "ponderação (g=25, h=4, f=29)\n";
    if (!pesosOk) ++falhas;

    std::cout << (falhas == 0 ? "\nTodos os testes passaram.\n" : "\nHá testes falhando.\n");
    return falhas == 0 ? 0 : 1;
}
