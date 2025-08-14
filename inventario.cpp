#include <iostream>
#include <cstring>
using namespace std;

#define MAX 20

void adicionarItem(int& tamanho, char**& inventario, char nomeItem[MAX]){
    tamanho++;
    char** novoInventario = new char*[tamanho];

    for (int i = 0; i < tamanho - 1; i++) {
        novoInventario[i] = inventario[i];
    }

    novoInventario[tamanho-1] = new char[strlen(nomeItem) + 1];
    strcpy(novoInventario[tamanho - 1], nomeItem);

    delete[] inventario;
    inventario = novoInventario;
}

void removerItem(int& tamanho, char**& inventario, char nomeItem[MAX]){
    int indiceRemover = -1;
    for (int i = 0; i < tamanho; i++) {
        if (strcmp(inventario[i], nomeItem) == 0) {
            indiceRemover = i;
            break;
        }
    }

    if (indiceRemover == -1){
        cout << "Não foi encontrado um item com esse nome (" << nomeItem << ")." << endl;
        return;
    }

    delete[] inventario[indiceRemover];

    for (int i = indiceRemover; i < tamanho - 1; i++) {
        inventario[i] = inventario[i + 1];
    }

    tamanho--;
}

void mostrarInventario(char** inventario, int tamanho){
    cout << "\n";
    cout << "  ---Inventário Atual---  " << endl;

    if(tamanho > 0){
        for(int i = 0; i < tamanho; i++){
            cout << "   Slot [" << i << "]: " << inventario[i] << endl;
        }
    } else {
        cout << "   Nenhum item foi encontrado" << endl;
    }
    cout << "  ----------------------  " << endl;
    cout << "\n";
}

void limparInventario(char**& inventario, int& tamanho){
    for (int i = 0; i < tamanho; i++) {
        delete[] inventario[i];
    }
    delete[] inventario;
    inventario = nullptr;
    tamanho = 0;
}

int main(){
    char adicionar = ' ', remover = ' ', limpar = ' ';
    int tamanho = 0, confirmacao = -1;
    char** inventario = nullptr;
    bool limparInv = false, finalizar = true;

    cout << "  ---Programa de Inventário---  " << endl;
    do{
        while(adicionar != 'S' && adicionar != 's' && adicionar != 'n' && adicionar != 'N'){
            cout << "Deseja adicionar um item (S/N): ";
            cin >> adicionar;
        }

        if(adicionar == 'N' || adicionar == 'n') break;

        while(adicionar == 'S' || adicionar == 's') {
            char nomeItem[MAX];

            cout << "Nome do Item: ";
            cin >> nomeItem;

            adicionarItem(tamanho, inventario, nomeItem);
            do {
                cout << "Deseja adicionar mais um item (S/N): ";
                cin >> adicionar;
            } while(adicionar != 'S' && adicionar != 's' && adicionar != 'n' && adicionar != 'N');
        }

        if(tamanho > 0){
            mostrarInventario(inventario, tamanho);

            while(limpar != 'S' && limpar != 's' && limpar != 'n' && limpar != 'N'){
                cout << "Deseja limpar o inventário (S/N): ";
                cin >> limpar;
            }

            if(limpar == 'S' || limpar == 's'){
                limparInventario(inventario, tamanho);
                limparInv = true;
                mostrarInventario(inventario, tamanho);
            }
        }

        if(tamanho > 0){
            int tamanho_atual = tamanho;

            while(remover != 'S' && remover != 's' && remover != 'n' && remover != 'N'){
                cout << "Deseja remover algum item (S/N): ";
                cin >> remover;
            }

            while(remover == 'S' || remover == 's') {
                char nomeItem[MAX];

                cout << "Nome do Item: ";
                cin >> nomeItem;

                removerItem(tamanho, inventario, nomeItem);
                if(tamanho > 0){
                    do {
                        cout << "Deseja remover algum item (S/N): ";
                        cin >> remover;
                    } while(remover != 'S' && remover != 's' && remover != 'n' && remover != 'N');
                } else break;
            }

            if(tamanho != tamanho_atual) mostrarInventario(inventario, tamanho);
        }

        while(confirmacao != 0 && confirmacao != 1){
                cout << "Finalizar (0) ou deseja modificar o inventário? (1)\nConfirmação: ";
                cin >> confirmacao;
        }

        if(confirmacao == 1){
            adicionar = ' ';
            remover = ' ';
            limpar = ' ';
            limparInv = false;
            confirmacao = -1;
            continue;
        }
        finalizar = false;
    } while(finalizar);

    if(!limparInv) limparInventario(inventario, tamanho);
    delete[] inventario;
    inventario = nullptr;

    cout << "  ---Programa Finalizado---  " << endl;
    return 0;
}
