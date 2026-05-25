#include <iostream>
#include "Validador.hpp"

using namespace std;

/*
Converte a string original em uma fila de caracteres, ignorando espaços.
Detecta as variáveis (letras) presentes e as armazena no array 'variaveis'.
Chama 'inserirMultiplicacao' para adicionar '*' onde necessário.
 */
void stringParaFila(string texto, Fila<char> &f, char variaveis[], int &numVars) {
    inicializar(f);
    numVars = 0;

    for (size_t i = 0; i < texto.size(); i++) {
        if (texto[i] != ' ') {
            queue(f, texto[i]);
            if (isalpha(texto[i])) {
                bool jaExiste = false;
                for (int j = 0; j < numVars; j++) {
                    if (variaveis[j] == texto[i]) {
                        jaExiste = true;
                        break;
                    }
                }
                if (!jaExiste) {
                    variaveis[numVars] = texto[i];
                    numVars++;
                }
            }
        }
    }
    inserirMultiplicacao(f);
}

/*
Exibe o conteúdo de uma fila sem destruí-la.
Cria uma fila temporária e restaura a original ao final.
 */
void mostrarFila(Fila<char> &f) {
    Fila<char> temp;
    inicializar(temp);
    char c;

    // exibe e copia para a temp
    while (!vazia(f)) {
        dequeue(f, c);
        cout << c;
        queue(temp, c);
    }
    cout << endl;

    // restaura a fila original
    while (!vazia(temp)) {
        dequeue(temp, c);
        queue(f, c);
    }
    liberar(temp);
}

/*
Retorna o valor numérico de uma variável (letra) a partir dos arrays.
 */
float valorVariavel(char c, char variaveis[], float valores[], int numVars) {
    for (int i = 0; i < numVars; i++) {
        if (variaveis[i] == c)
            return valores[i];
    }
    return 0.0;
}

/*
Solicita ao usuário os valores reais para cada variável identificada.
 */
void preencherValores(char variaveis[], float valores[], int numVars) {
    for (int i = 0; i < numVars; i++) {
        cout << "  Valor de " << variaveis[i] << ": ";
        cin >> valores[i];
        // tratamento básico de erro de entrada
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "  Entrada invalida! Tente novamente: ";
            cin >> valores[i];
        }
    }
}

/*
 Avalia a expressão em notação polonesa inversa.
 Recebe a fila por valor (cópia) para não destruir a original.
 */
float CalcularExpressao(Fila<char> &f, char variaveis[], float valores[], int numVars){
    Pilha<float> p;
    inicializar(p);
    char c;

    while (!vazia(f)) {
        dequeue(f, c);

        if (isalpha(c)) {
            float var = valorVariavel(c, variaveis, valores, numVars);
            push(p, var);
        }
        else if (isdigit(c)) {
            push(p, (float)(c - '0'));
        }
        else if (ehOperador(c)) {
            float a, b;
            pop(p, b);
            pop(p, a);
            float resultado = 0;
            switch (c) {
                case '+': resultado = a + b; break;
                case '-': resultado = a - b; break;
                case '*': resultado = a * b; break;
                case '/':
                    if (b == 0) {
                        cout << "Erro: divisao por zero!" << endl;
                        liberar(p);
                        return 0;
                    }
                    resultado = a / b;
                    break;
                case '^': resultado = pow(a, b); break;
            }
            push(p, resultado);
        }
    }

    float resultado;
    pop(p, resultado);
    liberar(p);
    return resultado;
}

int main() {
    string expressao;
    Fila<char> filaEntrada, filaSaida;
    char variaveis[26];
    float valores[26];
    int numVars = 0;

    // Inicializa as filas (necessário especialmente para versões dinâmicas)
    inicializar(filaEntrada);
    inicializar(filaSaida);

    cout << "Digite a expressao: ";
    getline(cin, expressao);

    if (validarExpressao(expressao)) {
        stringParaFila(expressao, filaEntrada, variaveis, numVars);
        converterNotacao(filaEntrada, filaSaida);

        cout << "Notacao polonesa reversa: ";
        mostrarFila(filaSaida);

        if (numVars > 0) {
            preencherValores(variaveis, valores, numVars);
        }

        float resultado = CalcularExpressao(filaSaida, variaveis, valores, numVars);
        cout << "Resultado: " << resultado << endl;
    } else {
        cout << "Expressao invalida!!!" << endl;
    }

    // Libera a memória das filas (essencial para versões dinâmicas)
    liberar(filaEntrada);
    liberar(filaSaida);

    return 0;
}
