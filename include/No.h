#ifndef INF112_NO_H
#define INF112_NO_H

class No {
private:
    long long _tempo_total;
    long long _publico_total;
    No *_esquerdo;
    No *_direito;

public:
    No(long long tempo_total, long long publico_total);
    ~No();

    long long get_tempo_total() const;
    long long get_publico_total() const;
    No *get_esquerdo() const;
    No *get_direito() const;

    void set_esquerdo(No *filho);
    void set_direito(No *filho);
};

#endif
