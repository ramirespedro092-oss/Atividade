#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int dado;
    struct No *proximo;
} No;

/* Estrutura que guarda todos os resultados de uma vez */
typedef struct {
    int quantidade;
    int maior;
    int menor;
    long soma;
    double media;
    int valido;          /* 0 = lista vazia */
} Estatisticas;

/* Insere no final (apenas para montar a lista de teste) */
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
   Calcula TODAS as estatisticas em UMA UNICA passada pela lista.
   ------------------------------------------------------------------ */
void calcularEstatisticas(No *inicio, Estatisticas *res) {
    res->quantidade = 0;
    res->maior = 0;
    res->menor = 0;
    res->soma = 0;
    res->media = 0.0;
    res->valido = 0;

    if (inicio == NULL) {
        return;                       /* lista vazia */
    }

    No *atual = inicio;
    int primeiro = 1;

    while (atual != NULL) {
        res->quantidade++;
        res->soma += atual->dado;

        if (primeiro) {
            /* inicializa maior e menor com o primeiro elemento real */
            res->maior = atual->dado;
            res->menor = atual->dado;
            primeiro = 0;
        } else {
            if (atual->dado > res->maior) {
                res->maior = atual->dado;
            }

            if (atual->dado < res->menor) {
                res->menor = atual->dado;
            }
        }

        atual = atual->proximo;       /* unico avanco da lista */
    }

    res->media = (double) res->soma / res->quantidade;
    res->valido = 1;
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
    Estatisticas est;
    int valores[] = {10, 20, 30, 40, 50};
    int i;

    for (i = 0; i < 5; i++) {
        if (!inserirFinal(&inicio, valores[i])) {
            printf("Erro ao alocar memoria.\n");
            liberarLista(&inicio);
            return 1;
        }
    }

    printf("Lista: ");
    exibirLista(inicio);

    calcularEstatisticas(inicio, &est);

    if (!est.valido) {
        printf("\nLista vazia: nao ha estatisticas.\n");
    } else {
        printf("\nQuantidade de elementos : %d\n", est.quantidade);
        printf("Maior valor             : %d\n", est.maior);
        printf("Menor valor             : %d\n", est.menor);
        printf("Soma dos elementos      : %ld\n", est.soma);
        printf("Media dos elementos     : %.2f\n", est.media);
    }

    liberarLista(&inicio);

    return 0;
}