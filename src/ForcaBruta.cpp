#include "ForcaBruta.h"

ForcaBruta::ForcaBruta(const Entrada &entrada) : ArvoreDecisao(entrada) {}

void ForcaBruta::construir(No *no, int nivel) {
    if (nivel == _entrada.get_num_palestras()) {
        return;
    }

    const Palestra &palestra = _entrada.get_palestra(nivel);

    no->set_esquerdo(criar_no(no->get_tempo_total() + palestra.get_duracao(),
                              no->get_publico_total() + palestra.get_publico()));
    construir(no->get_esquerdo(), nivel + 1);

    no->set_direito(criar_no(no->get_tempo_total(), no->get_publico_total()));
    construir(no->get_direito(), nivel + 1);
}

bool ForcaBruta::folha_viavel(const No *folha) const {
    return folha->get_tempo_total() <= _entrada.get_tempo_disponivel();
}
