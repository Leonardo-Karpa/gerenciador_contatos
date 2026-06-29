# Gerenciador de Contatos em C

Desafio da disciplina de Linguagem C: um programa de linha de comando para gerenciar contatos pessoais, aplicando structs, ponteiros, alocação dinâmica de memória e modularização em funções.

## Funcionalidades

- Adicionar contatos
- Listar todos os contatos
- Buscar contato pelo nome
- Remover contato
- Editar contato (extra)
- Ordenar contatos em ordem alfabética (extra)
- Contar total de contatos cadastrados
- Salvar contatos em arquivo / carregamento automático ao iniciar (extra)
- Encerrar o programa liberando toda a memória utilizada

## Estrutura do contato

```c
typedef struct {
    char nome[101];
    char telefone[21];
    char email[101];
} Contato;
```

## Funções principais

| Função | Descrição |
|---|---|
| `criar_contato()` | Aloca dinamicamente um novo contato |
| `exibir_contato()` | Exibe os dados de um contato |
| `buscar_contato()` | Busca um contato pelo nome |
| `validar_email()` | Valida se o e-mail contém `@` |
| `listar_todos()` | Lista todos os contatos |
| `liberar_memoria()` | Libera toda a memória alocada |
| `contar_contatos()` | Retorna o total de contatos |

## Como compilar e executar

```bash
gcc -Wall -Wextra -std=c11 -o gerenciador gerenciador_contatos.c
./gerenciador
```

Os contatos são salvos automaticamente em `contatos.txt` na pasta do programa.

## Testes

O código foi compilado sem warnings (`-Wall -Wextra`) e validado com AddressSanitizer/UBSan, sem leaks ou erros de memória detectados.
