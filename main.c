#include <ctype.h>

#include "soldado.h"
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DIM 50

// printf("│  Grupo Nº 17                                                 │\n");
//
// printf("│  Integrantes:                                                │\n");
//
// printf("│    -> Diangienda Nkana  - 20240092                           │\n");
//
// printf("│    -> Ivanildo Almeida  - 20240147                           │\n");
//
// printf("│    -> Erivaldo Caginga  - 20241000                           │\n");
//
// printf("│  Turma: 2º Ano T1                                            │\n");
/* TAD CLIENTE*/
void menu();
int ler_inteiro(char *s);
int validar_nome(char *s);

int main(void) {
  system("chcp 65001 > null"); /*serve para aceitar acentuações para pcs que não
                                  aceitam o locale.h*/
  menu();
  return 0;
}

int ler_inteiro(char *str) {
  char *final;
  long valor = strtol(str, &final, 10);

  if (*final != '\0') {
    // printf("Erro: entrada não é um número válido.\n");
    return -1;
  }

  return (int)valor;
}

int validar_nome(char *nome) {
  // Verifica se o nome está vazio
  if (nome == NULL || strlen(nome) == 0) {
    printf("[ O nome não pode estar vazio! ]\n");
    return 0;
  }

  // Verifica se contém apenas espaços em branco
  int apenasEspacos = 1;
  for (int i = 0; nome[i] != '\0'; i++) {
    if (nome[i] != ' ' && nome[i] != '\t' && nome[i] != '\n') {
      apenasEspacos = 0;
      break;
    }
  }

  if (apenasEspacos) {
    printf("[ O nome não pode conter apenas espaços! ]\n");
    return 0;
  }

  // Verifica se o tamanho é maior que 30
  if (strlen(nome) > 30) {
    printf("[ O nome não pode ter mais de 30 caracteres! ]\n");
    return 0;
  }

  return 1; // Nome válido
}

void menu() {

  noSoldado *lista = criarLista();
  int opcao, opcao_eliminar_no;
  int numero;
  char nome[DIM], input[DIM], input_nome[DIM], input_eliminar_no[DIM],
      input_numero[DIM];

  do {
    printf("\n\n\t-------------------------------------\n\n");
    printf("\t\tTAD *LISTA DE SOLDADOS* \n\n");
    printf("\t-------------------------------------\n\n");

    printf("\t\t1 - Adicionar\n");
    printf("\t\t2 - Adicionar N Soldados\n");
    printf("\t\t3 - Remover \n");
    printf("\t\t4 - Pesquisar \n");
    printf("\t\t5 - Listar\n");
    printf("\t\t6 - Sorteio\n");
    printf("\t\t7 - Informações\n");
    printf("\t\t8 - SAIR\n");
    fflush(stdin);

    printf("\nEscolha uma Opcao\n");
    gets(input);
    opcao = ler_inteiro(input);

    switch (opcao) {
    case 1: {

      // INPUT NOME
      fflush(stdin);
      do {
        printf("\n\t| Nome:\t");
        gets(nome);
      } while (!validar_nome(nome));

      lista = adicionar(lista, nome);
      if (lista) {
        system("cls");
        printf("\nSoldado Cadastrado com Sucesso!");
      }

      break;
    }
    case 2: {
      int qtd;
      printf("Quantidade de soldados: ");
      if (scanf("%d", &qtd) != 1 || qtd <= 0) {
        printf("Quantidade inválida!\n");
        break;
      }

      for (int i = 0; i < qtd; i++) {
        printf("Digite o nome do soldado: ");
        scanf("%49s", nome);
        lista = adicionar(lista, nome);
        if (lista) {
          system("cls");
        }
      }
      break;
    }

    case 3: {
      fflush(stdin);
      printf("\n\tNome:     ");
      gets(input_nome);
      fflush(stdin);
      do {
        printf("\n\t Deseja continuar [1-Sim/0-Não] ->   ", input_nome);
        gets(input_eliminar_no);
        opcao_eliminar_no = ler_inteiro(input_eliminar_no);
        if (opcao_eliminar_no < 0 || opcao_eliminar_no > 1) {
          printf("Opção Inválida");
        }
      } while (opcao_eliminar_no < 0 || opcao_eliminar_no > 1);

      if (opcao_eliminar_no == 0) {
        printf("\tMissão Abortada");
      } else {
        lista = remover(lista, input_nome);
      }
      break;
    }
    case 4: {
      fflush(stdin);
      printf("\n\tNome:   ");
      gets(input_nome);
      system("cls");

      pesquisar(lista, input_nome);
      break;
    }
    case 5:
      system("cls");
      imprimir(lista);
      break;
    case 6: {
      system("cls");
      do {

        printf("\n\n\tSEJA BEM-VINDO AO SORTEIO\n");
        printf("\tDigite o número que foi sorteado no chapéu:  ");
        gets(input_numero);
        numero = ler_inteiro(input_numero);
        if (numero < 0) {
          printf("[ O Número deve ser inteiro positivo ]\n");
        } else if (numero > 9999) {
          printf("[ O Número deve ter no máximo inteiro 4 dígitos ]\n");
        }
      } while (numero < 0 || numero > 9999);

      sorteio(lista, numero);
      break;
    }

    case 7: {

      printf("\tEste sistema foi desenvolvido para aplicar os nossos "
             "conhecimentos\n");
      printf("\tsobre Listas circulares simples, aprendidos com a \n");
      printf("\tEstimada Professora Sílvia António. \n\n");

      printf(
          "┌──────────────────────────────────────────────────────────────┐\n");
      printf(
          "│                     Dados do Grupo                           │\n");
      printf(
          "├──────────────────────────────────────────────────────────────┤\n");
      printf(
          "│  Grupo Nº 17                                                 │\n");
      printf(
          "│  Integrantes:                                                │\n");
      printf(
          "│    -> Diangienda Nkana  - 20240092                           │\n");
      printf(
          "│    -> Ivanildo Almeida  - 20240147                           │\n");
      printf(
          "│    -> Erivaldo Caginga  - 20241000                           │\n");
      printf(
          "│  Turma: 2º Ano T1                                            │\n");
      printf("└──────────────────────────────────────────────────────────────┘"
             "\n\n");
      printf("\n");
      printf(" CONTEXTO HISTÓRICO:\n");
      printf("─────────────────────────────────────────────────────────────────"
             "──\n");
      printf("Durante a 1ª Guerra Mundial, um grupo de soldados está cercado "
             "por\n");
      printf(
          "uma força inimiga. Não há esperanças de vitória sem a chegada de\n");
      printf("reforços. Os soldados entram num acordo para determinar qual "
             "deles\n");
      printf("deverá escapar para trazer ajuda.\n");
      printf("\n");
      printf(" REGRAS DO DESAFIO:\n");
      printf("─────────────────────────────────────────────────────────────────"
             "──\n");
      printf("1. Os soldados formam um círculo\n");
      printf("2. Um número N é sorteado e secretamente anotado num chapéu\n");
      printf("3. Um dos soldados também é sorteado aleatoriamente\n");
      printf("4. A partir dele, conta-se N soldados no sentido horário\n");
      printf("5. Quando a contagem alcança N, esse soldado é retirado do "
             "círculo\n");
      printf("6. A contagem reinicia com o soldado seguinte\n");
      printf(
          "7. O processo continua até restar apenas um soldado no círculo\n");
      printf("8. Este deverá montar o cavalo e ir pedir ajuda! \n");
      printf("\n");
      printf("-----------------------------------------------------------------"
             "-\n");
      printf("|   OBJETIVO: Simular esta situação usando Listas Circulares     "
             "  |\n");
      printf("|  Simples para um dado valor de N, imprimindo os nomes dos      "
             "  |\n");
      printf("|  soldados na ordem em que são escolhidos para a missão.        "
             "  |\n");
      printf("|----------------------------------------------------------------"
             "--|\n");
      printf("\n");
      break;
    }

    case 8: {
      break;
    }

    default:
      printf("Opcao Invalida!\n");
    }
  } while (opcao != 8);
}
