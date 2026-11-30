#include "No.h"

No::No(long long tempo_total, long long publico_total)
    : _tempo_total(tempo_total), _publico_total(publico_total),
      _esquerdo(nullptr), _direito(nullptr) {}

No::~No() {
    delete _esquerdo;
    delete _direito;
}

long long No::get_tempo_total() const {
    return _tempo_total;
}

long long No::get_publico_total() const {
    return _publico_total;
}

No *No::get_esquerdo() const {
    return _esquerdo;
}

No *No::get_direito() const {
    return _direito;
}

void No::set_esquerdo(No *filho) {
    _esquerdo = filho;
}

void No::set_direito(No *filho) {
    _direito = filho;
}
