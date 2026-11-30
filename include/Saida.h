#ifndef INF112_SAIDA_H
#define INF112_SAIDA_H

#include <string>

#include "ArvoreDecisao.h"
#include "Entrada.h"

class Saida {
public:
    static void escrever(const std::string &caminho, const Entrada &entrada,
                         const ArvoreDecisao &arvore);
};

#endif
