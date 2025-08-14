#pragma once
#include "classes.hpp"

extern std::string nomesComuns[5];
extern std::string nomesAprimorados[5];
extern std::string nomesElite[5];
extern std::string nomesBoss[5];
extern std::string nomesBossFinal[5];

Inimigo gerarInimigo(int fase, int indice);
void menu(Jogador& jogador);
bool combate(Jogador& jogador, Inimigo& inimigo);
int calcularPontos(Inimigo& inimigo);
