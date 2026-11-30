#include "Palestra.h"

Palestra::Palestra(const std::string &nome, int duracao, int publico)
    : _nome(nome), _duracao(duracao), _publico(publico) {}

const std::string &Palestra::get_nome() const {
    return _nome;
}

int Palestra::get_duracao() const {
    return _duracao;
}

int Palestra::get_publico() const {
    return _publico;
}
