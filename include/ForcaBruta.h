#ifndef INF112_FORCABRUTA_H
#define INF112_FORCABRUTA_H

#include "ArvoreDecisao.h"

class ForcaBruta : public ArvoreDecisao {
protected:
    virtual void construir(No *no, int nivel) override;
    virtual bool folha_viavel(const No *folha) const override;

public:
    ForcaBruta(const Entrada &entrada);
};

#endif
