#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "funcoes.hpp"
using namespace std;

int main() {
    srand(time(0));

    cout << "\n============================" << endl;
    cout << "||    JORNADA DO HERÓI    ||" << endl;
    cout << "============================" << endl;

    string nomeJogador;
    cout << "Digite seu nome, herói: ";
    getline(cin, nomeJogador);

    Jogador jogador(nomeJogador);

    char inicio;
    cout << "\nDeseja iniciar a jornada? (s/n): ";
    cin >> inicio;
    if (inicio != 's') {
        cout << "\nAté a próxima, guerreiro." << endl;
        return 0;
    }

    bool jogando = true;
    while (jogando) {
        for (int fase = 1; fase <= 5; fase++) {
            cout << "\n=========== FASE " << fase << " ===========\n";
            for (int i = 0; i < 3; i++) {
                Inimigo inimigo = gerarInimigo(fase, i);
                if (!combate(jogador, inimigo)) {
                    cout << "\n" << jogador.getNome() << " foi derrotado...\n";
                    break;
                } else {
                    int pontosGanhos = calcularPontos(inimigo);
                    jogador.ganharPontos(pontosGanhos);
                }
            }
            if (!jogador.estaVivo()) break;
            menu(jogador);
        }

        if (jogador.estaVivo()) {
            cout << "\nParabéns, " << jogador.getNome() << "! Você derrotou todos os inimigos e venceu a jornada!\n";
        }

        cout << "\nDeseja jogar novamente? (s/n): ";
        char r;
        cin >> r;
        if (r == 's') jogador.reset();
        else jogando = false;
    }

    cout << "\nFim do jogo. Obrigado por jogar!\n";
    return 0;
}
