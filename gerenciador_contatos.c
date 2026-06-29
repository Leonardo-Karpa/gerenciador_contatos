/*
 * ===========================================================
 *  GERENCIADOR DE CONTATOS - Desafio de Linguagem C
 * ===========================================================
 *
 * Conceitos aplicados:
 *  - Entrada e saida de dados (printf / scanf / fgets)
 *  - Funcoes e modularizacao do codigo
 *  - Manipulacao de strings
 *  - Alocacao dinamica de memoria (malloc / realloc)
 *  - Liberacao de memoria (free)
 *  - Estruturas (struct) e ponteiros
 *
 * Funcionalidades:
 *  - Adicionar, listar, buscar e remover contatos
 *  - Editar contatos                         (extra)
 *  - Ordenar contatos em ordem alfabetica     (extra)
 *  - Contar total de contatos cadastrados
 *  - Salvar / carregar contatos em arquivo    (extra)
 *  - Encerrar o programa liberando toda a memoria utilizada
 * ===========================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h> /* strcasecmp */

#define MAX_NOME 100
#define MAX_TELEFONE 20
#define MAX_EMAIL 100
#define ARQUIVO_CONTATOS "contatos.txt"
#define CAPACIDADE_INICIAL 4

/* ----------------------------------------------------------
 *  Estrutura que representa um contato
 * ---------------------------------------------------------- */
typedef struct {
    char nome[MAX_NOME + 1];
    char telefone[MAX_TELEFONE + 1];
    char email[MAX_EMAIL + 1];
} Contato;

/* ----------------------------------------------------------
 *  Prototipos das funcoes
 * ---------------------------------------------------------- */

/* Funcoes obrigatorias do desafio */
Contato *criar_contato(const char *nome, const char *telefone, const char *email);
void exibir_contato(const Contato *c, int indice);
int buscar_contato(Contato **lista, int total, const char *nome);
int validar_email(const char *email);
void listar_todos(Contato **lista, int total);
void liberar_memoria(Contato **lista, int total);
int contar_contatos(int total);

/* Funcoes de apoio / desafio extra */
Contato **adicionar_contato(Contato **lista, int *total, int *capacidade);
Contato **remover_contato(Contato **lista, int *total, const char *nome);
void editar_contato(Contato **lista, int total, const char *nome);
void ordenar_contatos(Contato **lista, int total);
int comparar_contatos(const void *a, const void *b);
void salvar_em_arquivo(Contato **lista, int total);
Contato **carregar_de_arquivo(Contato **lista, int *total, int *capacidade);

/* Funcoes utilitarias de entrada */
void limpar_buffer(void);
void ler_string(char *destino, int tamanho, const char *mensagem);
void exibir_menu(void);

/* ----------------------------------------------------------
 *  Funcao principal
 * ---------------------------------------------------------- */
int main(void) {
    Contato **lista = NULL;
    int total = 0;
    int capacidade = 0;
    int opcao;
    char nome_busca[MAX_NOME + 1];
    int indice;

    /* Carrega automaticamente os contatos salvos anteriormente, se existirem */
    lista = carregar_de_arquivo(lista, &total, &capacidade);

    do {
        exibir_menu();
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            limpar_buffer();
            opcao = -1;
            printf("\nEntrada invalida! Digite um numero.\n\n");
            continue;
        }
        limpar_buffer();

        switch (opcao) {
            case 1:
                lista = adicionar_contato(lista, &total, &capacidade);
                break;

            case 2:
                listar_todos(lista, total);
                break;

            case 3:
                ler_string(nome_busca, MAX_NOME, "Digite o nome a buscar: ");
                indice = buscar_contato(lista, total, nome_busca);
                if (indice >= 0) {
                    printf("\nContato encontrado:\n");
                    exibir_contato(lista[indice], indice + 1);
                } else {
                    printf("\nContato nao encontrado.\n");
                }
                break;

            case 4:
                ler_string(nome_busca, MAX_NOME, "Digite o nome do contato a remover: ");
                lista = remover_contato(lista, &total, nome_busca);
                break;

            case 5:
                ler_string(nome_busca, MAX_NOME, "Digite o nome do contato a editar: ");
                editar_contato(lista, total, nome_busca);
                break;

            case 6:
                ordenar_contatos(lista, total);
                printf("\nContatos ordenados em ordem alfabetica.\n");
                break;

            case 7:
                printf("\nTotal de contatos cadastrados: %d\n", contar_contatos(total));
                break;

            case 8:
                salvar_em_arquivo(lista, total);
                break;

            case 0:
                printf("\nSalvando contatos antes de encerrar...\n");
                salvar_em_arquivo(lista, total);
                printf("Encerrando o programa e liberando memoria...\n");
                break;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }
        printf("\n");
    } while (opcao != 0);

    liberar_memoria(lista, total);

    return 0;
}

/* ============================================================
 *  FUNCOES UTILITARIAS DE ENTRADA
 * ============================================================ */

/* Limpa o buffer de entrada ate encontrar uma quebra de linha */
void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Le uma linha de texto do usuario, removendo a quebra de linha final */
void ler_string(char *destino, int tamanho, const char *mensagem) {
    printf("%s", mensagem);
    if (fgets(destino, tamanho + 1, stdin) != NULL) {
        size_t len = strlen(destino);
        if (len > 0 && destino[len - 1] == '\n') {
            destino[len - 1] = '\0';
        }
    } else {
        destino[0] = '\0';
    }
}

/* Exibe o menu principal do programa */
void exibir_menu(void) {
    printf("============ GERENCIADOR DE CONTATOS ============\n");
    printf("1 - Adicionar contato\n");
    printf("2 - Listar todos os contatos\n");
    printf("3 - Buscar contato pelo nome\n");
    printf("4 - Remover contato\n");
    printf("5 - Editar contato\n");
    printf("6 - Ordenar contatos (ordem alfabetica)\n");
    printf("7 - Contar contatos cadastrados\n");
    printf("8 - Salvar contatos em arquivo\n");
    printf("0 - Sair\n");
    printf("===================================================\n");
}

/* ============================================================
 *  FUNCOES OBRIGATORIAS
 * ============================================================ */

/* Aloca dinamicamente um novo contato e copia os dados informados */
Contato *criar_contato(const char *nome, const char *telefone, const char *email) {
    Contato *novo = (Contato *) malloc(sizeof(Contato));
    if (novo == NULL) {
        printf("Erro: nao foi possivel alocar memoria para o contato.\n");
        return NULL;
    }

    strncpy(novo->nome, nome, MAX_NOME);
    novo->nome[MAX_NOME] = '\0';

    strncpy(novo->telefone, telefone, MAX_TELEFONE);
    novo->telefone[MAX_TELEFONE] = '\0';

    strncpy(novo->email, email, MAX_EMAIL);
    novo->email[MAX_EMAIL] = '\0';

    return novo;
}

/* Exibe os dados formatados de um unico contato */
void exibir_contato(const Contato *c, int indice) {
    if (c == NULL) return;
    printf("---------------------------------------------\n");
    printf("Contato #%d\n", indice);
    printf("Nome.....: %s\n", c->nome);
    printf("Telefone.: %s\n", c->telefone);
    printf("E-mail...: %s\n", c->email);
    printf("---------------------------------------------\n");
}

/* Verifica se um e-mail contem o caractere '@' (1 = valido, 0 = invalido) */
int validar_email(const char *email) {
    return strchr(email, '@') != NULL;
}

/* Busca um contato pelo nome (sem diferenciar maiusculas/minusculas).
 * Retorna o indice na lista ou -1 caso nao seja encontrado. */
int buscar_contato(Contato **lista, int total, const char *nome) {
    int i;
    for (i = 0; i < total; i++) {
        if (strcasecmp(lista[i]->nome, nome) == 0) {
            return i;
        }
    }
    return -1;
}

/* Lista todos os contatos cadastrados */
void listar_todos(Contato **lista, int total) {
    int i;
    if (total == 0) {
        printf("\nNenhum contato cadastrado.\n");
        return;
    }
    printf("\n===== LISTA DE CONTATOS (%d) =====\n", total);
    for (i = 0; i < total; i++) {
        exibir_contato(lista[i], i + 1);
    }
}

/* Libera toda a memoria alocada para os contatos e para o vetor de ponteiros */
void liberar_memoria(Contato **lista, int total) {
    int i;
    if (lista == NULL) return;
    for (i = 0; i < total; i++) {
        free(lista[i]);
    }
    free(lista);
}

/* Retorna a quantidade total de contatos cadastrados */
int contar_contatos(int total) {
    return total;
}

/* ============================================================
 *  FUNCOES EXTRAS (desafio extra)
 * ============================================================ */

/* Solicita os dados de um novo contato, valida o e-mail e adiciona
 * o contato a lista, expandindo a alocacao dinamica (realloc) quando
 * necessario */
Contato **adicionar_contato(Contato **lista, int *total, int *capacidade) {
    char nome[MAX_NOME + 1];
    char telefone[MAX_TELEFONE + 1];
    char email[MAX_EMAIL + 1];
    Contato *novo;
    Contato **nova_lista;

    ler_string(nome, MAX_NOME, "Nome: ");
    ler_string(telefone, MAX_TELEFONE, "Telefone: ");

    do {
        ler_string(email, MAX_EMAIL, "E-mail: ");
        if (!validar_email(email)) {
            printf("E-mail invalido! O e-mail deve conter o caractere '@'.\n");
        }
    } while (!validar_email(email));

    novo = criar_contato(nome, telefone, email);
    if (novo == NULL) {
        return lista;
    }

    /* Expande o vetor de ponteiros, se necessario */
    if (*total >= *capacidade) {
        int nova_capacidade = (*capacidade == 0) ? CAPACIDADE_INICIAL : (*capacidade * 2);
        nova_lista = (Contato **) realloc(lista, nova_capacidade * sizeof(Contato *));
        if (nova_lista == NULL) {
            printf("Erro: nao foi possivel expandir a lista de contatos.\n");
            free(novo);
            return lista;
        }
        lista = nova_lista;
        *capacidade = nova_capacidade;
    }

    lista[*total] = novo;
    (*total)++;
    printf("\nContato adicionado com sucesso!\n");
    return lista;
}

/* Remove um contato da lista pelo nome, liberando sua memoria e
 * reorganizando o vetor */
Contato **remover_contato(Contato **lista, int *total, const char *nome) {
    int indice = buscar_contato(lista, *total, nome);
    int i;

    if (indice == -1) {
        printf("\nContato nao encontrado.\n");
        return lista;
    }

    free(lista[indice]);
    for (i = indice; i < *total - 1; i++) {
        lista[i] = lista[i + 1];
    }
    (*total)--;
    printf("\nContato removido com sucesso!\n");
    return lista;
}

/* Edita o telefone e/ou e-mail de um contato existente.
 * Deixar o campo em branco mantem o valor atual. */
void editar_contato(Contato **lista, int total, const char *nome) {
    int indice = buscar_contato(lista, total, nome);
    char novo_telefone[MAX_TELEFONE + 1];
    char novo_email[MAX_EMAIL + 1];

    if (indice == -1) {
        printf("\nContato nao encontrado.\n");
        return;
    }

    printf("\nEditando contato '%s'. Deixe em branco para manter o valor atual.\n",
           lista[indice]->nome);

    ler_string(novo_telefone, MAX_TELEFONE, "Novo telefone: ");
    if (strlen(novo_telefone) > 0) {
        strncpy(lista[indice]->telefone, novo_telefone, MAX_TELEFONE);
        lista[indice]->telefone[MAX_TELEFONE] = '\0';
    }

    do {
        ler_string(novo_email, MAX_EMAIL, "Novo e-mail: ");
        if (strlen(novo_email) == 0) {
            break;
        }
        if (!validar_email(novo_email)) {
            printf("E-mail invalido! O e-mail deve conter o caractere '@'.\n");
        }
    } while (strlen(novo_email) > 0 && !validar_email(novo_email));

    if (strlen(novo_email) > 0) {
        strncpy(lista[indice]->email, novo_email, MAX_EMAIL);
        lista[indice]->email[MAX_EMAIL] = '\0';
    }

    printf("\nContato atualizado com sucesso!\n");
}

/* Funcao de comparacao usada pelo qsort para ordenar por nome */
int comparar_contatos(const void *a, const void *b) {
    Contato *const *ca = (Contato *const *) a;
    Contato *const *cb = (Contato *const *) b;
    return strcasecmp((*ca)->nome, (*cb)->nome);
}

/* Ordena os contatos em ordem alfabetica pelo nome */
void ordenar_contatos(Contato **lista, int total) {
    if (lista == NULL || total <= 1) return;
    qsort(lista, total, sizeof(Contato *), comparar_contatos);
}

/* Salva todos os contatos em um arquivo de texto (campos separados por ';') */
void salvar_em_arquivo(Contato **lista, int total) {
    FILE *arquivo = fopen(ARQUIVO_CONTATOS, "w");
    int i;

    if (arquivo == NULL) {
        printf("Erro: nao foi possivel abrir o arquivo para salvar.\n");
        return;
    }

    for (i = 0; i < total; i++) {
        fprintf(arquivo, "%s;%s;%s\n", lista[i]->nome, lista[i]->telefone, lista[i]->email);
    }

    fclose(arquivo);
    printf("\n%d contato(s) salvo(s) em '%s'.\n", total, ARQUIVO_CONTATOS);
}

/* Carrega os contatos a partir do arquivo de texto, caso ele exista */
Contato **carregar_de_arquivo(Contato **lista, int *total, int *capacidade) {
    FILE *arquivo = fopen(ARQUIVO_CONTATOS, "r");
    char linha[300];
    char *nome, *telefone, *email;
    Contato *novo;
    Contato **nova_lista;

    if (arquivo == NULL) {
        return lista; /* Nenhum arquivo encontrado: comeca com lista vazia */
    }

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        size_t len = strlen(linha);
        if (len > 0 && linha[len - 1] == '\n') {
            linha[len - 1] = '\0';
        }

        nome = strtok(linha, ";");
        telefone = strtok(NULL, ";");
        email = strtok(NULL, ";");

        if (nome == NULL || telefone == NULL || email == NULL) {
            continue;
        }

        novo = criar_contato(nome, telefone, email);
        if (novo == NULL) continue;

        if (*total >= *capacidade) {
            int nova_capacidade = (*capacidade == 0) ? CAPACIDADE_INICIAL : (*capacidade * 2);
            nova_lista = (Contato **) realloc(lista, nova_capacidade * sizeof(Contato *));
            if (nova_lista == NULL) {
                free(novo);
                continue;
            }
            lista = nova_lista;
            *capacidade = nova_capacidade;
        }

        lista[*total] = novo;
        (*total)++;
    }

    fclose(arquivo);
    if (*total > 0) {
        printf("\n%d contato(s) carregado(s) de '%s'.\n", *total, ARQUIVO_CONTATOS);
    }
    return lista;
}
