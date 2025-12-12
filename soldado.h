//
// Created by Diangienda on 11/12/2025.
//

#ifndef INC_2PP_SOLDADO_H
#define INC_2PP_SOLDADO_H

typedef struct no noSoldado;

noSoldado *criarLista();
noSoldado *criarNo(char *nome);
noSoldado *adicionar(noSoldado *l, char *nome);
noSoldado *remover(noSoldado *l, char *nome);
void pesquisar(noSoldado *l, char *nome);
void imprimir(noSoldado *l);
void sorteio(noSoldado *l, int n);
int gerarAleatorio(int min, int max);
int contarElementos(noSoldado *l);

#endif // INC_2PP_SOLDADO_H
