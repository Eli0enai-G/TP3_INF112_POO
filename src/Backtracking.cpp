#include "Backtracking.h"

Backtracking::Backtracking(const Entrada &entrada) : ArvoreDecisao(entrada) {}

void Backtracking::construir(No *no, int nivel) {
    if (nivel == _entrada.get_num_palestras()) {
        return;
    }

    const Palestra &palestra = _entrada.get_palestra(nivel);
    long long novo_tempo = no->get_tempo_total() + palestra.get_duracao();

    if (novo_tempo <= _entrada.get_tempo_disponivel()) {
        no->set_esquerdo(criar_no(
            novo_tempo, no->get_publico_total() + palestra.get_publico()));
        construir(no->get_esquerdo(), nivel + 1);
    }

    no->set_direito(criar_no(no->get_tempo_total(), no->get_publico_total()));
    construir(no->get_direito(), nivel + 1);
}

bool Backtracking::folha_viavel(const No *) const {
    return true;
}
