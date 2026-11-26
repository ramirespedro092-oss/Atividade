#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int dado;
    struct No *proximo;
} No;

/* Insere um elemento no FINAL da lista */
int inserirFinal(No **lista, int valor) {
    No *novo = malloc(sizeof(No));

    if (novo == NULL) {
        printf("Erro ao alocar memoria.\n");
        return 0;
    }

    novo->dado = valor;
    novo->proximo = NULL;          /* o novo no sera o ultimo */

    /* Caso 1: lista vazia -> o novo no e o primeiro e o ultimo */
    if (*lista == NULL) {
        *lista = novo;
        return 1;
    }

    /* Caso 2: percorre ate o ultimo no */
    No *atual = *lista;
    while (atual->proximo != NULL) {
        atual = atual->proximo;
    }

    /* Liga o antigo ultimo no ao novo no */
    atual->proximo = novo;

    return 1;
}

/* Exibe a lista completa */
void exibirLista(No *lista) {
    while (lista != NULL) {
        printf("%d -> ", lista->dado);
        lista = lista->proximo;
    }
    printf("NULL\n");
}

/* Libera a memoria */
void liberarLista(No *lista) {
    while (lista != NULL) {
        No *aux = lista;
        lista = lista->proximo;
        free(aux);
    }
}

int main(void) {
    No *lista = NULL;
    int quantidade, valor, i;

    printf("Quantos elementos deseja inserir? ");
    if (scanf("%d", &quantidade) != 1 || quantidade <= 0) {
        printf("Quantidade invalida.\n");
        return 1;
    }

    for (i = 0; i < quantidade; i++) {
        printf("Digite o valor: ");

        if (scanf("%d", &valor) != 1) {
            printf("Valor invalido.\n");
            liberarLista(lista);
            return 1;
        }

        if (!inserirFinal(&lista, valor)) {
            liberarLista(lista);
            return 1;
        }

        printf("Lista: ");
        exibirLista(lista);
    }

    liberarLista(lista);
    return 0;
}

Qual deles percorre a lista?

A inserção no final. Como a lista simplesmente encadeada só aponta para frente, não há como saber onde está o último nó sem caminhar por todos os elementos até encontrar aquele cujo proximo é NULL. Já a inserção no início trabalha apenas com o primeiro nó, por isso não precisa percorrer nada.