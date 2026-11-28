Menu para cadastrar, listar, buscar por ID, concluir e remover tarefas. Os IDs são gerados automaticamente.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
 
typedef struct Tarefa {
    int id;
    char descricao[100];
    int concluida;
    struct Tarefa *proximo;
} Tarefa;
 
void limparEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}
 
int cadastrar(Tarefa **inicio, int id) {
    Tarefa *novo = malloc(sizeof(Tarefa));
    if (novo == NULL) return 0;
    printf("Descricao: ");
    if (fgets(novo->descricao, sizeof(novo->descricao), stdin) == NULL) {
        free(novo); return 0;
    }
    if (strchr(novo->descricao, '\n') == NULL) limparEntrada();
    novo->descricao[strcspn(novo->descricao, "\n")] = '\0';
    if (novo->descricao[0] == '\0') { free(novo); return 0; }
    novo->id = id;
    novo->concluida = 0;
    novo->proximo = *inicio;
    *inicio = novo;
    printf("Tarefa cadastrada!\n");
    return 1;
}
 
void mostrar(Tarefa *t) {
    printf("ID: %d | %s | %s\n", t->id, t->descricao,
           t->concluida ? "Concluida" : "Pendente");
}
 
void listar(Tarefa *inicio) {
    if (inicio == NULL) printf("Lista vazia.\n");
    while (inicio != NULL) {
        mostrar(inicio);
        inicio = inicio->proximo;
    }
}
 
Tarefa *buscar(Tarefa *inicio, int id) {
    while (inicio != NULL) {
        if (inicio->id == id) return inicio;
        inicio = inicio->proximo;
    }
    return NULL;
}
void concluir(Tarefa *inicio, int id) {
    Tarefa *t = buscar(inicio, id);
    if (t == NULL) printf("Tarefa nao encontrada.\n");
    else {
        t->concluida = 1;
        printf("Tarefa concluida!\n");
    }
}
 
void remover(Tarefa **inicio, int id) {
    Tarefa *atual = *inicio, *anterior = NULL;
    while (atual != NULL && atual->id != id) {
        anterior = atual;
        atual = atual->proximo;
    }
    if (atual == NULL) {
        printf("Tarefa nao encontrada.\n"); return;
    }
    if (anterior == NULL) *inicio = atual->proximo;
    else anterior->proximo = atual->proximo;
    free(atual);
    printf("Tarefa removida!\n");
}
 
void liberar(Tarefa **inicio) {
    while (*inicio != NULL) {
        Tarefa *temp = *inicio;
        *inicio = temp->proximo;
        free(temp);
    }
}
