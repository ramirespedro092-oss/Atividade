#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int dado;
    struct No *proximo;
} No;

/* Insere no final (usado para montar as listas de teste) */
int inserirFinal(No **inicio, int valor) {
    No *novo = malloc(sizeof(No));

    if (novo == NULL) {
        return 0;
    }

    novo->dado = valor;
    novo->proximo = NULL;

    if (*inicio == NULL) {
        *inicio = novo;
    } else {
        No *atual = *inicio;

        while (atual->proximo != NULL) {
            atual = atual->proximo;
        }

        atual->proximo = novo;
    }

    return 1;
}

/* ------------------------------------------------------------------
   Une duas listas apenas alterando ponteiros.
   Retorna o inicio da lista resultante.
   Nenhum malloc e nenhum free aqui: os nos sao reaproveitados.
   ------------------------------------------------------------------ */
No *unirListas(No *lista1, No *lista2) {
    /* Se uma das listas estiver vazia, a outra e o resultado */
    if (lista1 == NULL) {
        return lista2;
    }

    if (lista2 == NULL) {
        return lista1;
    }

    /* Caminha ate o ultimo no da lista1 */
    No *ultimo = lista1;

    while (ultimo->proximo != NULL) {
        ultimo = ultimo->proximo;
    }

    /* Unica alteracao: o antigo ultimo passa a apontar para a lista2 */
    ultimo->proximo = lista2;

    return lista1;
}

void exibirLista(No *inicio) {
    while (inicio != NULL) {
        printf("%d -> ", inicio->dado);
        inicio = inicio->proximo;
    }

    printf("NULL\n");
}

void liberarLista(No **inicio) {
    No *atual;

    while (*inicio != NULL) {
        atual = *inicio;
        *inicio = atual->proximo;
        free(atual);
    }
}

int main(void) {
    No *lista1 = NULL;
    No *lista2 = NULL;
    No *resultado;
    int i;

    for (i = 10; i <= 30; i += 10) {
        if (!inserirFinal(&lista1, i)) {
            liberarLista(&lista1);
            return 1;
        }
    }

    for (i = 40; i <= 60; i += 10) {
        if (!inserirFinal(&lista2, i)) {
            liberarLista(&lista1);
            liberarLista(&lista2);
            return 1;
        }
    }

    printf("Lista 1: ");
    exibirLista(lista1);

    printf("Lista 2: ");
    exibirLista(lista2);

    /* Endereco dos nos, para provar que nao houve copia */
    printf("\nNo da lista1 com 30 : %p\n", (void *) lista1->proximo->proximo);
    printf("No da lista2 com 40 : %p\n", (void *) lista2);

    resultado = unirListas(lista1, lista2);

    printf("\nResultado esperado:\n");
    exibirLista(resultado);

    /* Libera uma vez so: os nos agora formam uma unica lista */
    liberarLista(&resultado);
    lista1 = NULL;
    lista2 = NULL;

    return 0;
}