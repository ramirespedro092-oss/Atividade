#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int dado;
    struct No *proximo;
} No;

/* ------------------------------------------------------------------
   Insere um valor mantendo a lista ordenada de forma crescente.
   Retorna 1 em caso de falha de memoria e 0 em caso de sucesso.
   ------------------------------------------------------------------ */
int inserirOrdenado(No **inicio, int valor) {
    No *novo = malloc(sizeof(No));

    if (novo == NULL) {
        return 1;
    }

    novo->dado = valor;
    novo->proximo = NULL;

    No *anterior = NULL;
    No *atual = *inicio;

    /* Avanca enquanto o valor do no for menor que o valor a inserir */
    while (atual != NULL && atual->dado < valor) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (anterior == NULL) {
        /* Insercao no inicio: lista vazia ou valor menor que o primeiro */
        novo->proximo = *inicio;
        *inicio = novo;
    } else {
        /* Insercao no meio ou no final */
        novo->proximo = atual;
        anterior->proximo = novo;
    }

    return 0;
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
    No *inicio = NULL;
    int valores[] = {50, 10, 40, 20, 30, 25};
    int i;

    for (i = 0; i < 6; i++) {
        printf("Inserindo %d...\n", valores[i]);

        if (inserirOrdenado(&inicio, valores[i])) {
            printf("Erro ao alocar memoria.\n");
            liberarLista(&inicio);
            return 1;
        }

        printf("Lista: ");
        exibirLista(inicio);
    }

    printf("\nLista final ordenada: ");
    exibirLista(inicio);

    liberarLista(&inicio);

    return 0;
}