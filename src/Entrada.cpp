#include "Entrada.h"

#include <cctype>
#include <cstdio>

#include "Excecoes.h"

Entrada::Entrada(const std::string &caminho) : _tempo_disponivel(0) {
    std::ifstream arquivo(caminho.c_str());
    if (!arquivo.is_open()) {
        throw ArquivoException(caminho);
    }

    int num_palestras = ler_inteiro(arquivo);
    if (num_palestras < 1 || num_palestras > MAX_PALESTRAS) {
        throw EntradaInvalidaException();
    }

    _tempo_disponivel = ler_inteiro(arquivo);
    if (_tempo_disponivel < 1 || _tempo_disponivel > MAX_TEMPO) {
        throw EntradaInvalidaException();
    }

    for (int i = 0; i < num_palestras; i++) {
        std::string nome;
        arquivo >> nome;
        if (arquivo.fail()) {
            throw EntradaInvalidaException();
        }

        int duracao = ler_inteiro(arquivo);
        int publico = ler_inteiro(arquivo);
        if (duracao <= 0 || publico <= 0) {
            throw EntradaInvalidaException();
        }

        _palestras.push_back(Palestra(nome, duracao, publico));
    }
}

int Entrada::ler_inteiro(std::ifstream &arquivo) {
    int valor = 0;
    arquivo >> valor;
    if (arquivo.fail()) {
        throw EntradaInvalidaException();
    }

    int proximo = arquivo.get();
    if (proximo != EOF && !std::isspace(proximo)) {
        throw EntradaInvalidaException();
    }
    return valor;
}

int Entrada::get_tempo_disponivel() const {
    return _tempo_disponivel;
}

int Entrada::get_num_palestras() const {
    return static_cast<int>(_palestras.size());
}

const Palestra &Entrada::get_palestra(int indice) const {
    return _palestras[indice];
}
