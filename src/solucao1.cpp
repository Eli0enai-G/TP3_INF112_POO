#include <exception>
#include <iostream>
#include <stdexcept>

#include "ForcaBruta.h"
#include "Entrada.h"
#include "Saida.h"

int main(int argc, char *argv[]) {
    try {
        if (argc != 3) {
            throw std::invalid_argument("Uso: ./solucao1 <palestras> <saida>");
        }

        Entrada entrada(argv[1]);

        ForcaBruta arvore(entrada);
        arvore.resolver();

        Saida::escrever(argv[2], entrada, arvore);
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}
