#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int dado;
    struct No *proximo;
} No;

/* Insere no final para montar a lista de teste */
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

/* Remove o primeiro no */
void removerInicio(No **inicio) {
    if (*inicio == NULL) {
        printf("Lista vazia. Nada para remover.\n");
        return;
    }

    No *aux = *inicio;
    *inicio = aux->proximo;
    free(aux);
}

/* Remove o ultimo no */
void removerFinal(No **inicio) {
    if (*inicio == NULL) {
        printf("Lista vazia. Nada para remover.\n");
        return;
    }

    /* Se houver apenas um no */
    if ((*inicio)->proximo == NULL) {
        free(*inicio);
        *inicio = NULL;
        return;
    }

    No *atual = *inicio;

    /* Para no penultimo no */
    while (atual->proximo->proximo != NULL) {
        atual = atual->proximo;
    }

    free(atual->proximo);
    atual->proximo = NULL;
}

/* Remove a primeira ocorrencia do valor informado */
void removerValor(No **inicio, int valor) {
    No *atual = *inicio;
    No *anterior = NULL;

    while (atual != NULL && atual->dado != valor) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) {
        printf("Valor %d nao encontrado na lista.\n", valor);
        return;
    }

    if (anterior == NULL) {
        /* O valor esta no primeiro no */
        *inicio = atual->proximo;
    } else {
        /* Liga o anterior ao no seguinte */
        anterior->proximo = atual->proximo;
    }

    free(atual);
}

/* Exibe o conteudo da lista */
void exibirLista(No *inicio) {
    while (inicio != NULL) {
        printf("%d -> ", inicio->dado);
        inicio = inicio->proximo;
    }

    printf("NULL\n");
}

/* Libera os nos restantes */
void liberarLista(No **inicio) {
    while (*inicio != NULL) {
        removerInicio(inicio);
    }
}

int main(void) {
    No *inicio = NULL;
    int valores[] = {10, 20, 30, 40, 50};

    for (int i = 0; i < 5; i++) {
        if (!inserirFinal(&inicio, valores[i])) {
            printf("Erro ao alocar memoria.\n");
            liberarLista(&inicio);
            return 1;
        }
    }

    printf("Lista original:\n");
    exibirLista(inicio);

    removerInicio(&inicio);
    printf("\nApos remover do inicio:\n");
    exibirLista(inicio);

    removerFinal(&inicio);
    printf("\nApos remover do final:\n");
    exibirLista(inicio);

    removerValor(&inicio, 30);
    printf("\nApos remover o valor 30:\n");
    exibirLista(inicio);

    liberarLista(&inicio);

    return 0;
}