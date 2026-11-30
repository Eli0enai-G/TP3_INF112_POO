#ifndef INF112_PALESTRA_H
#define INF112_PALESTRA_H

#include <string>

class Palestra {
private:
    std::string _nome;
    int _duracao;
    int _publico;

public:
    Palestra(const std::string &nome, int duracao, int publico);

    const std::string &get_nome() const;
    int get_duracao() const;
    int get_publico() const;
};

#endif
