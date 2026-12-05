#include <iostream>

#include "instancia.hpp"

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Uso: " << argv[0] << " <instancia.xml>\n";
        return 1;
    }
    try {
        Instancia I = carregarInstancia(argv[1]);
        imprimirResumo(I);
    } catch (const std::exception& e) {
        std::cerr << "Erro: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
