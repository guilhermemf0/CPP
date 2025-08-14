#pragma once
#include <string>
#include <iostream>

class Personagem {
protected:
    std::string nome;
    int vida;

public:
    Personagem(std::string n, int v);
    virtual void receberDano(int dano);
    bool estaVivo();
    void mostrarStatus();
    std::string getNome();
    int getVida();
    virtual ~Personagem() = default;
};

class Jogador : public Personagem {
    int pontos;
    int danoBase;
    int custoCura;

public:
    Jogador(std::string n);
    void atacar(Personagem& alvo);
    void ganharPontos(int p);
    void mostrarStatusCompleto();
    void loja();
    void reset();
};

class Inimigo : public Personagem {
    std::string tipo;
    int vidaTotal;

public:
    Inimigo(std::string n, int v, std::string t);
    void atacar(Personagem& alvo);
    void mostrarStatusCompleto();
    std::string getTipo();
    int getVidaTotal();
};
