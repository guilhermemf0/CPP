#include "funcoes.hpp"
#include <iostream>
#include <cstdlib>
#include <algorithm>
using namespace std;

string nomesComuns[5] = { "Goblin", "Rato Gigante", "Esqueleto", "Zumbi", "Slime" };
string nomesAprimorados[5] = { "Goblin Espadachim", "Rato Mutante", "Esqueleto Flamejante", "Zumbi Veloz", "Slime Venenoso" };
string nomesElite[5] = { "Capitão Goblin", "Rato Rei", "Guardião Esquelético", "Zumbi de Elite", "Slime de Cristal" };
string nomesBoss[5] = { "Senhor das Sombras", "Rainha Rato", "Lorde Esqueleto", "Zumbidante", "Slime Colossal" };
string nomesBossFinal[5] = { "Apocalipse", "O Devorador", "Rei da Morte", "Ancião do Caos", "Slime Divino" };

Inimigo gerarInimigo(int fase, int indice) {
    string tipo;
    string nome;
    int vidaMin;

    if (fase == 3 && indice == 2) tipo = "Boss";
    else if (fase == 5 && indice == 2) tipo = "Boss Final";
    else if (fase >= 4) tipo = "Elite";
    else if (fase >= 2) tipo = "Aprimorado";
    else tipo = "Comum";

    if (tipo == "Comum") vidaMin = 25 + rand() % 6;
    else if (tipo == "Aprimorado") vidaMin = 35 + rand() % 6;
    else if (tipo == "Elite") vidaMin = 50 + rand() % 6;
    else if (tipo == "Boss") vidaMin = 75 + rand() % 6;
    else vidaMin = 120 + rand() % 11;

    string* lista;
    if (tipo == "Comum") lista = nomesComuns;
    else if (tipo == "Aprimorado") lista = nomesAprimorados;
    else if (tipo == "Elite") lista = nomesElite;
    else if (tipo == "Boss") lista = nomesBoss;
    else lista = nomesBossFinal;

    nome = lista[rand() % 5];
    return Inimigo(nome, vidaMin, tipo);
}

void menu(Jogador& jogador) {
    cout << "\n========= MENU =========\n";
    cout << "1. Ver Status\n";
    cout << "2. Loja\n";
    cout << "3. Voltar ao Jogo\n";
    cout << "========================\n";
    int opc;
    cin >> opc;
    if (opc == 1) jogador.mostrarStatusCompleto();
    else if (opc == 2) jogador.loja();
}

bool combate(Jogador& jogador, Inimigo& inimigo) {
    cout << "\n=== Combate contra " << inimigo.getNome() << " ===\n";
    while (jogador.estaVivo() && inimigo.estaVivo()) {
        cout << "\n1. Atacar\n2. Menu\nEscolha: ";
        int acao;
        cin >> acao;
        if (acao == 2) menu(jogador);
        else {
            jogador.atacar(inimigo);
            if (inimigo.estaVivo()) inimigo.atacar(jogador);
        }
        jogador.mostrarStatus();
        inimigo.mostrarStatus();
    }
    return jogador.estaVivo();
}

int calcularPontos(Inimigo& inimigo) {
    int vidaOriginal = inimigo.getVidaTotal();
    return max(1, vidaOriginal / 4);
}
