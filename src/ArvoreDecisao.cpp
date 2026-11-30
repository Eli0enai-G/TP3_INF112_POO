#include "ArvoreDecisao.h"

ArvoreDecisao::ArvoreDecisao(const Entrada &entrada)
    : _raiz(nullptr), _nos_criados(0), _melhor_publico(-1), _melhor_tempo(0),
      _entrada(entrada) {}

ArvoreDecisao::~ArvoreDecisao() {
    delete _raiz;
}

void ArvoreDecisao::resolver() {
    delete _raiz;
    _raiz = nullptr;
    _nos_criados = 0;
    _melhor_publico = -1;
    _melhor_tempo = 0;
    _melhor_escolha.clear();
    _escolha_atual.clear();

    _raiz = criar_no(0, 0);
    construir(_raiz, 0);
    buscar_melhor(_raiz, 0);
}

No *ArvoreDecisao::criar_no(long long tempo_total, long long publico_total) {
    No *novo = new No(tempo_total, publico_total);
    _nos_criados++;
    return novo;
}

void ArvoreDecisao::buscar_melhor(const No *no, int nivel) {
    if (no == nullptr) {
        return;
    }

    if (nivel == _entrada.get_num_palestras()) {
        if (folha_viavel(no) && no->get_publico_total() > _melhor_publico) {
            _melhor_publico = no->get_publico_total();
            _melhor_tempo = no->get_tempo_total();
            _melhor_escolha = _escolha_atual;
        }
        return;
    }

    _escolha_atual.push_back(nivel);
    buscar_melhor(no->get_esquerdo(), nivel + 1);
    _escolha_atual.pop_back();

    buscar_melhor(no->get_direito(), nivel + 1);
}

int ArvoreDecisao::get_nos_criados() const {
    return _nos_criados;
}

long long ArvoreDecisao::get_melhor_publico() const {
    return _melhor_publico;
}

long long ArvoreDecisao::get_melhor_tempo() const {
    return _melhor_tempo;
}

const std::vector<int> &ArvoreDecisao::get_melhor_escolha() const {
    return _melhor_escolha;
}
