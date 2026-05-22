#include <iostream>
#include "Validador.hpp"

using namespace std;

void stringParaFila(string texto, Fila<char> &f){
    inicializar(f);

    for(int i = 0; i < texto.size(); i++){
        if(texto[i] != ' '){
            queue(f, texto[i]);
        }
    }
    inserirMultiplicacao(f);
}

void mostrarFila(Fila<char> f){
    char c;
    Fila<char> temp;
    inicializar(temp);
    while( !vazia(f) ){
        dequeue(f, c);
        cout << c;
        queue(temp, c);
    }
    cout << endl;

    while( !vazia(temp) ){
        dequeue(temp, c);
        queue(f, c);
    }
}

int main(){

    string expressao;
    Fila<char> filaEntrada, filaSaida;

    cout << "Digite a expressao: ";
    getline(cin, expressao);

    if (validarExpressao(expressao)){
        stringParaFila(expressao, filaEntrada);
        converterNotacao(filaEntrada, filaSaida);
        mostrarFila(filaSaida);
    } else {
        cout << "Expressao invalida!!!" << endl;
    }

    return 0;
}
