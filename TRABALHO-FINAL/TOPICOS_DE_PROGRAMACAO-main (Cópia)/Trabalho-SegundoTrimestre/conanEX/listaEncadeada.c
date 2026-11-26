#include "listaEncadeada.h"


Node* criar_lista(void) {
    Node *cabecalho = (Node*) malloc(sizeof(Node));
    if (cabecalho == NULL) {
        printf("Erro crítico: Falha na alocação de memória para o nó cabeçalho.\n");
        return NULL;
    }
    cabecalho->data = 0;
    cabecalho->next = NULL;
    return cabecalho;
}


bool inserir_inicio(Node *cabecalho, int valor) {
    if (cabecalho == NULL) return false;

    Node *novo_no = (Node*) malloc(sizeof(Node));
    if (novo_no == NULL) {
        printf("Erro: Falha na alocação de memória para novo nó.\n");
        return false;
    }

    novo_no->data = valor;
    novo_no->next = cabecalho->next;
    cabecalho->next = novo_no;

    return true;
}


bool inserir_fim(Node *cabecalho, int valor) {
    if (cabecalho == NULL) return false;

    Node *novo_no = (Node*) malloc(sizeof(Node));
    if (novo_no == NULL) {
        printf("Erro: Falha na alocação de memória para novo nó.\n");
        return false;
    }

    novo_no->data = valor;
    novo_no->next = NULL;

    Node *atual = cabecalho;
    while (atual->next != NULL) {
        atual = atual->next;
    }

    atual->next = novo_no;
    return true;
}


bool inserir_ordenado(Node *cabecalho, int valor) {
    if (cabecalho == NULL) return false;

    Node *novo_no = (Node*) malloc(sizeof(Node));
    if (novo_no == NULL) {
        printf("Erro: Falha na alocação de memória para novo nó.\n");
        return false;
    }

    novo_no->data = valor;

    /* Avança até o último nó cujo valor é maior ou igual ao novo. */
    Node *anterior = cabecalho;
    while (anterior->next != NULL && anterior->next->data >= valor) {
        anterior = anterior->next;
    }

    novo_no->next = anterior->next;
    anterior->next = novo_no;
    return true;
}


Node* buscar(Node *cabecalho, int valor) {
    if (cabecalho == NULL) return NULL;

    Node *atual = cabecalho->next;
    while (atual != NULL) {
        if (atual->data == valor) {
            return atual;
        }
        atual = atual->next;
    }
    return NULL;
}


bool remover(Node *cabecalho, int valor) {
    if (cabecalho == NULL || cabecalho->next == NULL) {
        return false;
    }

    Node *anterior = cabecalho;
    Node *atual = cabecalho->next;

    while (atual != NULL && atual->data != valor) {
        anterior = atual;
        atual = atual->next;
    }

    if (atual == NULL) {
        return false;
    }

    anterior->next = atual->next;
    free(atual);
    return true;
}


void exibir_lista(Node *cabecalho) {
    if (cabecalho == NULL) return;

    Node *atual = cabecalho->next;
    printf("Cabeçalho -> ");
    while (atual != NULL) {
        printf("[%d] -> ", atual->data);
        atual = atual->next;
    }
    printf("NULL\n");
}


void destruir_lista(Node *cabecalho) {
    if (cabecalho == NULL) return;

    Node *atual = cabecalho;
    while (atual != NULL) {
        Node *proximo = atual->next;
        free(atual);
        atual = proximo;
    }
}
