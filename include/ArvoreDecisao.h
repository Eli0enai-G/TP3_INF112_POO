#ifndef INF112_ARVOREDECISAO_H
#define INF112_ARVOREDECISAO_H

#include <vector>

#include "Entrada.h"
#include "No.h"

class ArvoreDecisao {
private:
    No *_raiz;
    int _nos_criados;

    long long _melhor_publico;
    long long _melhor_tempo;
    std::vector<int> _melhor_escolha;
    std::vector<int> _escolha_atual;

    void buscar_melhor(const No *no, int nivel);

protected:
    const Entrada &_entrada;

    No *criar_no(long long tempo_total, long long publico_total);

    virtual void construir(No *no, int nivel) = 0;
    virtual bool folha_viavel(const No *folha) const = 0;

public:
    ArvoreDecisao(const Entrada &entrada);
    virtual ~ArvoreDecisao();

    void resolver();

    int get_nos_criados() const;
    long long get_melhor_publico() const;
    long long get_melhor_tempo() const;
    const std::vector<int> &get_melhor_escolha() const;
};

#endif
