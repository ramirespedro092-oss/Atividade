#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int dado;
    struct No *proximo;
} No;

/* Insere no final (apenas para montar a lista de teste) */
int inserirFinal(No **lista, int valor) {
    No *novo = malloc(sizeof(No));
    if (novo == NULL) return 0;

    novo->dado = valor;
    novo->proximo = NULL;

    if (*lista == NULL) {
        *lista = novo;
        return 1;
    }

    No *atual = *lista;
    while (atual->proximo != NULL) {
        atual = atual->proximo;
    }
    atual->proximo = novo;

    return 1;
}

/* ------------------------------------------------------------------
   BUSCA SEQUENCIAL
   Retorna: endereco do no encontrado ou NULL se nao existir.
   Preenche *posicao com a posicao (1, 2, 3...) ou 0 se nao achar.
   ------------------------------------------------------------------ */
No *buscar(No *lista, int valor, int *posicao) {
    No *atual = lista;
    int pos = 1;

    while (atual != NULL) {
        if (atual->dado == valor) {
            if (posicao != NULL) {
                *posicao = pos;      /* achou: guarda a posicao */
            }
            return atual;            /* retorna o endereco do no */
        }

        atual = atual->proximo;
        pos++;
    }

    if (posicao != NULL) {
        *posicao = 0;                /* nao encontrado */
    }
    return NULL;
}

void exibirLista(No *lista) {
    while (lista != NULL) {
        printf("%d -> ", lista->dado);
        lista = lista->proximo;
    }
    printf("NULL\n");
}

void liberarLista(No *lista) {
    while (lista != NULL) {
        No *aux = lista;
        lista = lista->proximo;
        free(aux);
    }
}

int main(void) {
    No *lista = NULL;
    No *encontrado;
    int quantidade, valor, i, posicao;

    printf("Quantos elementos na lista? ");
    if (scanf("%d", &quantidade) != 1 || quantidade <= 0) {
        printf("Quantidade invalida.\n");
        return 1;
    }

    for (i = 0; i < quantidade; i++) {
        printf("Digite o %d.o valor: ", i + 1);
        if (scanf("%d", &valor) != 1) {
            liberarLista(lista);
            return 1;
        }
        inserirFinal(&lista, valor);
    }

    printf("\nLista: ");
    exibirLista(lista);

    printf("\nValor a procurar: ");
    if (scanf("%d", &valor) != 1) {
        liberarLista(lista);
        return 1;
    }

    encontrado = buscar(lista, valor, &posicao);

    if (encontrado != NULL) {
        printf("\nValor %d encontrado!\n", valor);
        printf("Endereco do no : %p\n", (void *) encontrado);
        printf("Posicao        : %d.o elemento\n", posicao);
        printf("Conteudo       : %d\n", encontrado->dado);
    } else {
        printf("\nValor %d nao encontrado na lista.\n", valor);
        printf("Retorno da funcao: NULL\n");
    }

    liberarLista(lista);
    return 0;
}

Se retornasse apenas um int, seria preciso percorrer a lista outra vez para chegar ao nó.

Detalhes importantes
NULL como resposta de "não existe" é o padrão em C, pois NULL é um endereço inválido, nunca confundido com um nó real.
A posição é devolvida por referência (int *posicao), porque a função já usa o return para o ponteiro. É a forma de retornar dois valores em C.
posicao começa em 1, seguindo a numeração que as pessoas usam (1º, 2º, 3º...). Se quiser índice de vetor, comece em 0.
Complexidade O(n): no pior caso (valor no fim ou inexistente) percorre todos os nós. A busca é sequencial justamente porque a lista não tem acesso direto por índice.
Se o valor aparece mais de uma vez, a função retorna o primeiro encontrado — por isso o return está dentro do while.
Não libere a memória antes de usar o ponteiro retornado, senão ele se torna um ponteiro inválido.