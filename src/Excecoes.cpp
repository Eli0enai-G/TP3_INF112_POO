#include "Excecoes.h"

ArquivoException::ArquivoException(const std::string &nome_arquivo)
    : std::runtime_error("Erro: nao foi possivel abrir o arquivo " + nome_arquivo) {}

EntradaInvalidaException::EntradaInvalidaException()
    : std::runtime_error("Erro: arquivo de entrada invalido") {}
