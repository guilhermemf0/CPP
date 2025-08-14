#include "classes.hpp"
#include <cstdlib>
#include <iostream>

Personagem::Personagem(std::string n, int v) : nome(n), vida(v) {}

void Personagem::receberDano(int dano) {
    vida -= dano;
    if (vida < 0) vida = 0;
}

bool Personagem::estaVivo() { return vida > 0; }

void Personagem::mostrarStatus() {
    std::cout << "[ " << nome << " ] Vida: " << vida << std::endl;
}

std::string Personagem::getNome() { return nome; }
int Personagem::getVida() { return vida; }

Jogador::Jogador(std::string n) : Personagem(n, 150), pontos(0), danoBase(10), custoCura(5) {}

void Jogador::atacar(Personagem& alvo) {
    int dano = danoBase + (rand() % 6);
    std::cout << "\n>> " << nome << " ataca " << alvo.getNome() << " causando " << dano << " de dano!\n";
    alvo.receberDano(dano);
}

void Jogador::ganharPontos(int p) {
    pontos += p;
    std::cout << "\n+" << p << " pontos! Total: " << pontos << std::endl;
}

void Jogador::mostrarStatusCompleto() {
    std::cout << "\n======= STATUS DO JOGADOR =======\n";
    mostrarStatus();
    std::cout << "Dano Base: " << danoBase << " | Pontos: " << pontos << " | Custo Cura: " << custoCura << std::endl;
    std::cout << "================================\n";
}

void Jogador::loja() {
    std::cout << "\n[ LOJA ]\nCada +5 de dano custa 10 pontos.\nCura total custa " << custoCura << " pontos.\nVocê tem " << pontos << " pontos.\n";
    std::cout << "1. Comprar dano\n2. Curar\nEscolha: ";
    int op;
    std::cin >> op;
    if (op == 1 && pontos >= 10) {
        danoBase += 5;
        pontos -= 10;
        std::cout << "\n[+] Dano aumentado! Novo dano base: " << danoBase << std::endl;
    } else if (op == 2 && pontos >= custoCura) {
        vida = 150;
        pontos -= custoCura;
        custoCura++;
        std::cout << "\n[+] Vida restaurada para 150! Novo custo de cura: " << custoCura << std::endl;
    } else {
        std::cout << "\n[!] Opção inválida ou pontos insuficientes.\n";
    }
}

void Jogador::reset() {
    vida = 150;
    pontos = 0;
    danoBase = 10;
    custoCura = 5;
}

Inimigo::Inimigo(std::string n, int v, std::string t) : Personagem(n, v), tipo(t), vidaTotal(v) {}

void Inimigo::atacar(Personagem& alvo) {
    int dano = (rand() % 10) + 5;
    std::cout << "<< " << nome << " (" << tipo << ") ataca " << alvo.getNome() << " causando " << dano << " de dano!\n";
    alvo.receberDano(dano);
}

void Inimigo::mostrarStatusCompleto() {
    std::cout << "\n===== INIMIGO =====\n";
    mostrarStatus();
    std::cout << "Tipo: " << tipo << "\n";
    std::cout << "===================\n";
}

std::string Inimigo::getTipo() { return tipo; }
int Inimigo::getVidaTotal() { return vidaTotal; }
