#ifndef INF112_ENTRADA_H
#define INF112_ENTRADA_H

#include <fstream>
#include <string>
#include <vector>

#include "Palestra.h"

class Entrada {
private:
    static const int MAX_PALESTRAS = 15;
    static const int MAX_TEMPO = 1000;

    int _tempo_disponivel;
    std::vector<Palestra> _palestras;

    int ler_inteiro(std::ifstream &arquivo);

public:
    Entrada(const std::string &caminho);

    int get_tempo_disponivel() const;
    int get_num_palestras() const;
    const Palestra &get_palestra(int indice) const;
};

#endif
