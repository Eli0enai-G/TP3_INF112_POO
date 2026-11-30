#include "Saida.h"

#include <fstream>
#include <vector>

#include "Excecoes.h"

void Saida::escrever(const std::string &caminho, const Entrada &entrada,
                     const ArvoreDecisao &arvore) {
    std::ofstream arquivo(caminho.c_str());
    if (!arquivo.is_open()) {
        throw ArquivoException(caminho);
    }

    arquivo << arvore.get_melhor_publico() << '\n';
    arquivo << arvore.get_melhor_tempo() << '\n';

    const std::vector<int> &escolha = arvore.get_melhor_escolha();
    for (std::size_t i = 0; i < escolha.size(); i++) {
        if (i > 0) {
            arquivo << ' ';
        }
        arquivo << entrada.get_palestra(escolha[i]).get_nome();
    }
    arquivo << '\n';

    arquivo << "Nos criados: " << arvore.get_nos_criados() << '\n';
}
