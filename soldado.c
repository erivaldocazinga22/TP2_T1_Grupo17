
//
// Created by Diangienda on 11/12/2025.
//
#include "soldado.h"
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct no {
  char nome[50];
  struct no *prox;
};

noSoldado *criarLista() { return NULL; }

noSoldado *criarNo(char *nome) {
  noSoldado *novo = (noSoldado *)malloc(sizeof(noSoldado));

  if (!novo)
    printf("Erro ao criar No\n");

  strcpy(novo->nome, nome);
  novo->prox = NULL;

  return novo;
}

noSoldado *adicionar(noSoldado *l, char *nome) {

  noSoldado *novo = criarNo(nome);
  if (!novo)
    return NULL;

  if (!l) {
    novo->prox = novo;
    return novo;
  }

  noSoldado *aux = l;

  while (aux->prox != l)
    aux = aux->prox;

  novo->prox = aux->prox;
  aux->prox = novo;

  return l;
}

void imprimir(noSoldado *l) {
  // Cabeçalho da tabela
  printf("\n");
  printf("+--------------------------------+\n");
  printf("| Nomes                          |\n");
  printf("+--------------------------------+\n");

  // Verifica se a lista está vazia
  if (l == NULL) {
    printf("|    Nenhum soldado cadastrado   |\n");
    printf("+--------------------------------+\n");
    return;
  }

  // Imprime cada cliente5
  noSoldado *aux = l;
  do {
    printf("| %-30s |\n", aux->nome);
    aux = aux->prox;
  } while (aux != l);

  // Rodapé da tabela
  printf("+--------------------------------+\n");
  printf("\n");
}

noSoldado *remover(noSoldado *l, char *nome) {

  system("chcp 65001 > null");
  if (!l) {
    printf("A Lista está vazia\n");
    return NULL;
  }

  noSoldado *aux = l;
  noSoldado *prev = NULL;

  // Se A Lista tem apenas um elemento
  if (aux->prox == l) {
    if (strcmp(aux->nome, nome) == 0) {
      free(aux);
      printf("Soldado Removido com Sucesso!\n");
      return NULL;
    } else {
      printf("Nome não encontrado\n");
      return l;
    }
  }

  // Remover o primeiro elemento (cabeça)
  if (strcmp(l->nome, nome) == 0) {

    noSoldado *ultimo = l;
    while (ultimo->prox != l) {
      ultimo = ultimo->prox;
    }

    ultimo->prox = l->prox;
    noSoldado *novo_l = l->prox;
    free(l);
    printf("Soldado Removido com Sucesso!\n");
    return novo_l;
  }

  // Remover elemento no meio ou final
  prev = l;
  aux = l->prox;

  while (aux != l) { // Percorre até voltar ao início
    if (strcmp(aux->nome, nome) == 0) {
      prev->prox = aux->prox;
      free(aux);
      printf("Soldado Removido com Sucesso!\n");
      return l;
    }
    prev = aux;
    aux = aux->prox;
  }

  printf("Nome não encontrado\n");
  return l;
}

void pesquisar(noSoldado *l, char *nome) {
  if (!l) {
    printf("Lista Vazia\n");
    return;
  }

  noSoldado *aux = l;

  // Percorre a lista circular até voltar ao início ou encontrar
  while (aux->prox != l && strcmp(aux->nome, nome) != 0) {
    aux = aux->prox;
  }

  printf("\n");
  printf("+--------------------------------+\n");
  printf("| Resultado da Pesquisa          |\n");
  printf("+--------------------------------+\n");

  // Verifica se encontrou
  if (strcmp(aux->nome, nome) == 0) {
    printf("| Soldado encontrado:            |\n");
    printf("| %-30s |\n", aux->nome);
  } else {
    printf("| Soldado '%s' não encontrado |\n", nome);
  }

  printf("+--------------------------------+\n\n");
}

int gerarAleatorio(int min, int max) { return min + rand() % (max - min + 1); }

int contarElementos(noSoldado *l) {
  if (!l)
    return 0;
  int cont = 0;

  noSoldado *aux = l;
  do {
    cont++;
    aux = aux->prox;
  } while (aux != l);

  return cont;
}

void sorteio(noSoldado *l, int n) {

  if (!l) {
    printf("A Lista está Vazia\n");
    return;
  }

  // Se existir apenas um soldado.
  if (l == l->prox) {
    printf("O soldado %s foi escolhido para a missão.", l->nome);
    return;
  }

  // Sortear o nome
  srand(time(NULL));
  int indice_sorteado = gerarAleatorio(0, contarElementos(l) - 1);

  char nome_sorteado[50];
  int i = 0;
  noSoldado *sorteado = l;
  while (i < indice_sorteado) {
    sorteado = sorteado->prox;
    i++;
  }

  strcpy(nome_sorteado, sorteado->nome);

  printf("\n O Nome sorteado foi %s \n\n", nome_sorteado);
  noSoldado *prev = NULL;
  int contador = 1;
  int rodada = 0;
  while (sorteado != sorteado->prox) {
    printf("\n%d rodada\n", rodada + 1);
    while (contador < n) {
      prev = sorteado;
      sorteado = sorteado->prox;
      contador++;
    }
    printf("\tO soldado %s foi retirado do círculo\n", sorteado->nome);
    prev->prox = sorteado->prox;
    free(sorteado);
    sorteado = prev->prox;

    contador = 1;
    rodada++;
  }

  printf("\nO soldado %s foi escolhido para a missão", sorteado->nome);
}
