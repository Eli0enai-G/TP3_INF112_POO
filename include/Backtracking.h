#ifndef INF112_BACKTRACKING_H
#define INF112_BACKTRACKING_H

#include "ArvoreDecisao.h"

class Backtracking : public ArvoreDecisao {
protected:
    virtual void construir(No *no, int nivel) override;
    virtual bool folha_viavel(const No *folha) const override;

public:
    Backtracking(const Entrada &entrada);
};

#endif
