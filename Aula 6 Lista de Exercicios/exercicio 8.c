#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Contato {
    char nome[50];
    char telefone[20];
    struct Contato *proximo;
} Contato;

/* Le textos com espacos e remove a quebra de linha */
int lerTexto(const char *mensagem, char *texto, int tamanho) {
    printf("%s", mensagem);

    if (fgets(texto, tamanho, stdin) == NULL) {
        return 0;
    }

    if (strchr(texto, '\n') != NULL) {
        texto[strcspn(texto, "\n")] = '\0';
    } else {
        /* Descarta caracteres que ultrapassaram o limite */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }

    return 1;
}

/* Cadastra um contato no inicio da lista */
void cadastrarContato(Contato **agenda) {
    Contato *novo = malloc(sizeof(Contato));

    if (novo == NULL) {
        printf("Erro ao alocar memoria.\n");
        return;
    }

    if (!lerTexto("Nome: ", novo->nome, sizeof(novo->nome)) ||
        !lerTexto("Telefone: ", novo->telefone, sizeof(novo->telefone))) {
        free(novo);
        return;
    }

    novo->proximo = *agenda;
    *agenda = novo;

    printf("Contato cadastrado!\n");
}

/* Retorna o primeiro contato com o nome informado */
Contato *buscarContato(Contato *agenda, const char *nome) {
    while (agenda != NULL) {
        if (strcmp(agenda->nome, nome) == 0) {
            return agenda;
        }

        agenda = agenda->proximo;
    }

    return NULL;
}

/* Remove o primeiro contato com o nome informado */
void removerContato(Contato **agenda, const char *nome) {
    Contato *atual = *agenda;
    Contato *anterior = NULL;

    while (atual != NULL && strcmp(atual->nome, nome) != 0) {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL) {
        printf("Contato nao encontrado.\n");
        return;
    }

    if (anterior == NULL) {
        *agenda = atual->proximo;
    } else {
        anterior->proximo = atual->proximo;
    }

    free(atual);
    printf("Contato removido!\n");
}

/* Exibe todos os contatos */
void listarContatos(Contato *agenda) {
    if (agenda == NULL) {
        printf("Agenda vazia.\n");
        return;
    }

    printf("\n--- CONTATOS ---\n");

    while (agenda != NULL) {
        printf("Nome: %s\n", agenda->nome);
        printf("Telefone: %s\n", agenda->telefone);
        printf("--------------------\n");

        agenda = agenda->proximo;
    }
}

/* Libera toda a memoria da agenda */
void liberarAgenda(Contato **agenda) {
    while (*agenda != NULL) {
        Contato *aux = *agenda;
        *agenda = aux->proximo;
        free(aux);
    }
}

int main(void) {
    Contato *agenda = NULL;
    Contato *encontrado;
    char nome[50];
    char entrada[50];
    int opcao;

    while (1) {
        printf("\n--- AGENDA TELEFONICA ---\n");
        printf("1 - Cadastrar contato\n");
        printf("2 - Buscar contato pelo nome\n");
        printf("3 - Remover contato\n");
        printf("4 - Listar todos os contatos\n");
        printf("0 - Sair\n");

        if (!lerTexto("Escolha uma opcao: ", entrada, sizeof(entrada))) {
            break;
        }

        /* Valida se a entrada contem somente um numero */
        char extra;
        if (sscanf(entrada, "%d %c", &opcao, &extra) != 1) {
            printf("Opcao invalida.\n");
            continue;
        }

        if (opcao == 0) {
            break;
        }

        switch (opcao) {
            case 1:
                cadastrarContato(&agenda);
                break;

            case 2:
                if (!lerTexto("Nome para buscar: ", nome, sizeof(nome))) {
                    break;
                }

                encontrado = buscarContato(agenda, nome);

                if (encontrado != NULL) {
                    printf("Nome: %s\n", encontrado->nome);
                    printf("Telefone: %s\n", encontrado->telefone);
                } else {
                    printf("Contato nao encontrado.\n");
                }
                break;

            case 3:
                if (lerTexto("Nome para remover: ", nome, sizeof(nome))) {
                    removerContato(&agenda, nome);
                }
                break;

            case 4:
                listarContatos(agenda);
                break;

            default:
                printf("Opcao invalida.\n");
        }
    }

    liberarAgenda(&agenda);
    printf("Agenda encerrada.\n");

    return 0;
}