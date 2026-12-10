#include <iostream>
#include <random>
#include <string>

#include "aleatoria.hpp"
#include "avaliacao.hpp"
#include "grasp.hpp"
#include "instancia.hpp"
#include "solucao.hpp"

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Uso: " << argv[0] << " <instancia.xml> [alpha=0.2] [semente=1]\n";
        return 1;
    }
    try {
        Instancia I = carregarInstancia(argv[1]);
        double alpha = argc > 2 ? std::stod(argv[2]) : 0.2;
        unsigned semente = argc > 3 ? static_cast<unsigned>(std::stoul(argv[3])) : 1;
        if (alpha < 0.0 || alpha > 1.0) {
            std::cerr << "Erro: alpha deve estar entre 0 e 1 (recebi " << alpha << ")\n";
            return 1;
        }

        std::cout << I.nome << ": " << I.nProf << " professores, " << I.nTurmas
                  << " turmas, " << I.eventos.size() << " eventos\n"
                  << "alpha=" << alpha << " semente=" << semente << "\n\n";

        std::mt19937 rng(semente);

        Solucao A = solucaoAleatoria(I, rng);
        std::cout << "Solução aleatória (consistente: " << (solucaoConsistente(I, A) ? "sim" : "NÃO") << ")\n";
        imprimirAvaliacao(avaliar(I, A));

        Solucao G = construirGRASP(I, alpha, rng);
        std::cout << "\nSolução GRASP (consistente: " << (solucaoConsistente(I, G) ? "sim" : "NÃO") << ")\n";
        imprimirQuadro(I, G);
        imprimirAvaliacao(avaliar(I, G));
    } catch (const std::exception& e) {
        std::cerr << "Erro: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
