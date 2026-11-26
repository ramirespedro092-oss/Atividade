#include <stdio.h>
#include <stdlib.h>

/* ------------------------------------------------------------
   Estrutura do no da lista simplesmente encadeada
   ------------------------------------------------------------ */
typedef struct No
{
    int dado;
    struct No *proximo;
} No;

/* ------------------------------------------------------------
   Insere um novo elemento no INICIO da lista.
   Recebe o ponteiro do inicio por referencia (No **lista),
   pois o inicio da lista sera alterado.
   Retorna 1 se a alocacao deu certo e 0 se faltou memoria.
   ------------------------------------------------------------ */
int inserirInicio(No **lista, int valor)
{
    /* 1 passo: alocar memoria para o novo no */
    No *novo = (No *) malloc(sizeof(No));

    if (novo == NULL)
    {
        return 0;   /* falha na alocacao */
    }

    /* 2 passo: guardar o valor no campo dado */
    novo->dado = valor;

    /* 3 passo: o proximo do novo no passa a ser o antigo primeiro no
                (se a lista estiver vazia, isso vale NULL) */
    novo->proximo = *lista;

    /* 4 passo: o inicio da lista passa a apontar para o novo no */
    *lista = novo;

    return 1;
}

/* ------------------------------------------------------------
   Exibe a lista completa:  valor -> valor -> ... -> NULL
   ------------------------------------------------------------ */
void imprimirLista(No *lista)
{
    No *atual = lista;

    if (atual == NULL)
    {
        printf("Lista vazia.\n");
        return;
    }

    while (atual != NULL)
    {
        printf("%d -> ", atual->dado);
        atual = atual->proximo;
    }

    printf("NULL\n");
}

/* ------------------------------------------------------------
   Libera toda a memoria alocada (boa pratica)
   ------------------------------------------------------------ */
void liberarLista(No **lista)
{
    No *atual = *lista;
    No *proximo;

    while (atual != NULL)
    {
        proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }

    *lista = NULL;
}

/* ------------------------------------------------------------
   Programa principal
   ------------------------------------------------------------ */
int main(void)
{
    No *lista = NULL;   /* lista comeca vazia */
    int quantidade;
    int valor;
    int i;

    printf("Quantos elementos deseja inserir no inicio? ");
    if (scanf("%d", &quantidade) != 1 || quantidade <= 0)
    {
        printf("Entrada invalida.\n");
        return 1;
    }

    for (i = 0; i < quantidade; i++)
    {
        printf("Digite o %d.o valor: ", i + 1);

        if (scanf("%d", &valor) != 1)
        {
            printf("Valor invalido. Encerrando.\n");
            break;
        }

        if (!inserirInicio(&lista, valor))
        {
            printf("Erro: memoria insuficiente.\n");
            break;
        }

        /* apos CADA insercao, mostra a lista completa */
        printf("Lista apos a insercao de %d: ", valor);
        imprimirLista(lista);
    }

    printf("\nLista final: ");
    imprimirLista(lista);

    liberarLista(&lista);

    return 0;
}
