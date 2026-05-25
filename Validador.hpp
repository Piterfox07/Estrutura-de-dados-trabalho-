#ifndef VALIDADOR_H
#define VALIDADOR_H

#include <iostream>
#include <string>
#include <cctype>
#include <cmath>
#include "PilhaEstatica.hpp"
//#include "PilhaEncadeada.hpp"
//#include "FilaEstatica.hpp"
//#include "FilaEncadeada.hpp"
#include "FilaCircular.hpp"

using namespace std;

// FUNÇÕES AUXILIARES

bool ehOperador(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
}

bool ehAbertura(char c) {
    return (c == '(' || c == '[' || c == '{');
}

bool ehFechamento(char c) {
    return (c == ')' || c == ']' || c == '}');
}

int prioridade(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

bool combina(char abre, char fecha) {
    return (abre == '(' && fecha == ')') ||
           (abre == '[' && fecha == ']') ||
           (abre == '{' && fecha == '}');
}

// VALIDAÇÃO SINTÁTICA
bool validarExpressao(string expressao) {
    Pilha<char> validador;
    inicializar(validador);

    bool ultimoFoiOperando = false;
    bool temOperando = false;
    bool ultimoFoiFechamento = false;

    for (int i = 0; i < expressao.length(); i++) {
        char c = expressao[i];
        if (isspace(c)) continue;

        if (isdigit(c)) {
            if (ultimoFoiOperando && !ultimoFoiFechamento) {
                cout << "Erro, operando em posicao invalida" << endl;
                liberar(validador);
                return false;
            }
            ultimoFoiOperando = true;
            temOperando = true;
            ultimoFoiFechamento = false;
        }
        else if (isalpha(c)) {
            ultimoFoiOperando = true;
            temOperando = true;
            ultimoFoiFechamento = false;
        }
        else if (ehOperador(c)) {
            if (!ultimoFoiOperando) {
                cout << "Erro, operador '" << c << "' em posicao invalida" << endl;
                liberar(validador);
                return false;
            }
            ultimoFoiOperando = false;
            ultimoFoiFechamento = false;
        }
        else if (ehAbertura(c)) {
            push(validador, c);
            ultimoFoiOperando = false;
            ultimoFoiFechamento = false;
        }
        else if (ehFechamento(c)) {
            char abre;
            if (vazia(validador) || !pop(validador, abre) || !combina(abre, c) || !ultimoFoiOperando) {
                cout << "Erro, fechamento '" << c << "' em posicao invalida" << endl;
                liberar(validador);
                return false;
            }
            ultimoFoiOperando = true;
            ultimoFoiFechamento = true;
        }
        else {
            cout << "Erro, caractere '" << c << "' invalido" << endl;
            liberar(validador);
            return false;
        }
    }

    if (!vazia(validador)) {
        cout << "Erro, existem parenteses, colchetes ou chaves que nao foram fechados" << endl;
        liberar(validador);
        return false;
    }

    if (!temOperando) {
        cout << "Erro, a expressao nao contem operandos" << endl;
        return false;
    }

    if (!ultimoFoiOperando) {
        cout << "Erro, a expressao nao pode terminar com um operador" << endl;
        return false;
    }

    return true;
}

// INSERIR MULTIPLICAÇÃO EXPLÍCITA
/*
 Percorre a fila e insere '*' onde houver multiplicação implícita.
 Ex: "3ab+3" -> "3*a*b+3"
 */
void inserirMultiplicacao(Fila<char> &f) {
    if (vazia(f)) return;

    char atual, prox;
    Fila<char> nova;
    inicializar(nova);

    dequeue(f, atual);

    while (!vazia(f)) {
        dequeue(f, prox);
        queue(nova, atual);

        bool cond1 = (isalnum(atual) || atual == ')' || atual == ']' || atual == '}');
        bool cond2 = (isalnum(prox) || prox == '(' || prox == '[' || prox == '{');

        if (cond1 && cond2) {
            queue(nova, '*');
        }

        atual = prox;
    }
    queue(nova, atual);   // último elemento

    // transfere de volta para a fila original
    inicializar(f);
    while (!vazia(nova)) {
        dequeue(nova, atual);
        queue(f, atual);
    }
    liberar(nova);
}

// CONVERSÃO PARA NOTAÇÃO POLONESA REVERSA
/*
 Converte a expressão infixa (já com multiplicações explícitas) para RPN.
 PARÂMETROS:
    entrada - fila de caracteres (será usada)
    saida   - fila que receberá a expressão em RPN
 */
void converterNotacao(Fila<char> &entrada, Fila<char> &saida) {
    Pilha<char> operadores;
    inicializar(operadores);
    inicializar(saida);

    char c, topoPilha;

    while (!vazia(entrada)) {
        dequeue(entrada, c);

        if (isalnum(c)) {
            queue(saida, c);
        } else if (ehAbertura(c)) {
            push(operadores, c);
        } else if (ehFechamento(c)) {
            if (!vazia(operadores)) {
                top(operadores, topoPilha);
                while (!vazia(operadores) && !ehAbertura(topoPilha)) {
                    pop(operadores, topoPilha);
                    queue(saida, topoPilha);
                    if (!vazia(operadores))
                        top(operadores, topoPilha);
                }
                pop(operadores, topoPilha);
            }
        } else if (ehOperador(c)) {
            while (!vazia(operadores)) {
                top(operadores, topoPilha);
                if (ehOperador(topoPilha) && prioridade(topoPilha) >= prioridade(c)) {
                    pop(operadores, topoPilha);
                    queue(saida, topoPilha);
                } else {
                    break;
                }
            }
            push(operadores, c);
        }
    }

    while (!vazia(operadores)) {
        pop(operadores, c);
        queue(saida, c);
    }

    liberar(operadores);
}

#endif
