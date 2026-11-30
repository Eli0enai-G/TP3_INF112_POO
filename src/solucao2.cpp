#include <exception>
#include <iostream>
#include <stdexcept>

#include "Backtracking.h"
#include "Entrada.h"
#include "Saida.h"

int main(int argc, char *argv[]) {
    try {
        if (argc != 3) {
            throw std::invalid_argument("Uso: ./solucao2 <palestras> <saida>");
        }

        Entrada entrada(argv[1]);

        Backtracking arvore(entrada);
        arvore.resolver();

        Saida::escrever(argv[2], entrada, arvore);
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}
