#ifndef INF112_EXCECOES_H
#define INF112_EXCECOES_H

#include <stdexcept>
#include <string>

class ArquivoException : public std::runtime_error {
public:
    ArquivoException(const std::string &nome_arquivo);
};

class EntradaInvalidaException : public std::runtime_error {
public:
    EntradaInvalidaException();
};

#endif
