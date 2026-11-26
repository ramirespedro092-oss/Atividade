#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Tarefa {
    int id;
    char descricao[100];
    int concluida;
    struct Tarefa *proximo;
} Tarefa;

/* Le texto, incluindo espacos */
int lerTexto(const char *mensagem, char *texto, int tamanho) {
    printf("%s", mensagem);

    if (fgets(texto, tamanho, stdin) == NULL) {
        return 0;
    }

    if (strchr(texto, '\n') != NULL) {
        texto[strcspn(texto, "\n")] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }

    return 1;
}

/* Solicita um numero inteiro */
int lerInteiro(const char *mensagem, int *numero) {
    char entrada[50];
    char extra;

    while (lerTexto(mensagem, entrada, sizeof(entrada))) {
        if (sscanf(entrada, "%d %c", numero, &extra) == 1) {
            return 1;
        }

        printf("Entrada invalida. Digite um numero inteiro.\n");
    }

    return 0;
}

/* Cadastra uma tarefa no final da lista */
int cadastrarTarefa(Tarefa **lista, int id) {
    Tarefa *nova = malloc(sizeof(Tarefa));

    if (nova == NULL) {
        printf("Erro ao alocar memoria.\n");
        return 0;
    }

    if (!lerTexto("Descricao: ", nova->descricao,
                  sizeof(nova->descricao))) {
        free(nova);
        return 0;
    }

    if (nova->descricao[0] == '\0') {
        printf("A descricao nao pode estar vazia.\n");
        free(nova);
        return 0;
    }

    nova->id = id;
    nova->concluida = 0;
    nova->proximo = NULL;

    if (*lista == NULL) {
        *lista = nova;
    } else {
        Tarefa *atual = *lista;

        while (atual->proximo != NULL) {
            atual = atual->proximo;
        }

        atual->proximo = nova;
    }

    printf("Tarefa cadastrada! ID: %d\n", id);
    return 1;
}

/* Exibe uma tarefa */
void exibirTarefa(const Tarefa *tarefa) {
    printf("ID: %d\n", tarefa->id);
    printf("Descricao: %s\n", tarefa->descricao);
    printf("Status: %s\n",
           tarefa->concluida ? "Concluida" : "Pendente");
    printf("------------------------\n");
}

/* Lista todas as tarefas */
void listarTarefas(Tarefa *lista) {
    if (lista == NULL) {
        printf("Nenhuma tarefa cadastrada.\n");
        return;
    }

    printf("\n--- LISTA DE TAREFAS ---\n");

    while (lista != NULL) {
        exibirTarefa(lista);
        lista = lista->proximo;
    }
}

/* Localiza uma tarefa pelo identificador */
Tarefa *buscarTarefa(Tarefa *lista, int id) {
    while (lista != NULL) {
        if (lista->id == id) {
            return lista;
        }

        lista = lista->proximo;
    }

    return NULL;
}

/* Marca uma tarefa como concluida */
void concluirTarefa(Tarefa *lista, int id) {
    Tarefa *tarefa = buscarTarefa(lista, id);

    if (tarefa == NULL) {
        printf("Tarefa nao encontrada.\n");
    } else if (tarefa->concluida) {
        printf("Essa tarefa ja esta concluida.\n");
    } else {
        tarefa->concluida = 1;
        printf("Tarefa marcada como concluida!\n");
    }
}

/* Remove uma tarefa pelo identificador */
void removerTarefa(Tarefa **lista, int id) {
    Tarefa *atual = *lista;
    Tarefa *anterior = NULL;

    while (atual != NULL && atual->id != id) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) {
        printf("Tarefa nao encontrada.\n");
        return;
    }

    if (anterior == NULL) {
        *lista = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }

    free(atual);
    printf("Tarefa removida!\n");
}

/* Libera toda a memoria alocada */
void liberarTarefas(Tarefa **lista) {
    while (*lista != NULL) {
        Tarefa *aux = *lista;
        *lista = aux->proximo;
        free(aux);
    }
}

int main(void) {
    Tarefa *lista = NULL;
    Tarefa *encontrada;
    int opcao;
    int id;
    int proximoId = 1;

    while (1) {
        printf("\n--- GERENCIADOR DE TAREFAS ---\n");
        printf("1 - Cadastrar tarefa\n");
        printf("2 - Listar tarefas\n");
        printf("3 - Buscar tarefa pelo ID\n");
        printf("4 - Marcar tarefa como concluida\n");
        printf("5 - Remover tarefa\n");
        printf("0 - Sair\n");

        if (!lerInteiro("Escolha uma opcao: ", &opcao)) {
            break;
        }

        if (opcao == 0) {
            break;
        }

        switch (opcao) {
            case 1:
                if (cadastrarTarefa(&lista, proximoId)) {
                    proximoId++;
                }
                break;

            case 2:
                listarTarefas(lista);
                break;

            case 3:
                if (lerInteiro("ID da tarefa: ", &id)) {
                    encontrada = buscarTarefa(lista, id);

                    if (encontrada != NULL) {
                        exibirTarefa(encontrada);
                    } else {
                        printf("Tarefa nao encontrada.\n");
                    }
                }
                break;

            case 4:
                if (lerInteiro("ID da tarefa: ", &id)) {
                    concluirTarefa(lista, id);
                }
                break;

            case 5:
                if (lerInteiro("ID da tarefa: ", &id)) {
                    removerTarefa(&lista, id);
                }
                break;

            default:
                printf("Opcao invalida.\n");
        }
    }

    liberarTarefas(&lista);
    printf("Memoria liberada. Programa encerrado.\n");

    return 0;
}