#include "Interface_Deque.h"
#include <stdlib.h>

typedef struct No {
    int dado;
    struct No *anterior;
    struct No *proximo;
} No;

struct Deque {
    No *inicio;
    No *fim;
};

Deque* criar_deque(void) {
    Deque *d = (Deque*) malloc(sizeof(Deque));
    if (d != NULL) {
        d->inicio = NULL;
        d->fim = NULL;
    }
    return d;
}

int deque_vazio(const Deque *d) {
    return (d == NULL || d->inicio == NULL);
}

void push_front(Deque *d, int dado) {
    if (d == NULL) return;

    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL) return;

    novo->dado = dado;
    novo->anterior = NULL;
    novo->proximo = d->inicio;

    if (deque_vazio(d)) {
        d->fim = novo;
    } else {
        d->inicio->anterior = novo;
    }
    d->inicio = novo;
}

void push_back(Deque *d, int dado) {
    if (d == NULL) return;

    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL) return;

    novo->dado = dado;
    novo->proximo = NULL;
    novo->anterior = d->fim;

    if (deque_vazio(d)) {
        d->inicio = novo;
    } else {
        d->fim->proximo = novo;
    }
    d->fim = novo;
}

int pop_front(Deque *d) {
    if (deque_vazio(d)) return -1;

    No *temp = d->inicio;
    int valor = temp->dado;

    d->inicio = d->inicio->proximo;
    if (d->inicio == NULL) {
        d->fim = NULL;
    } else {
        d->inicio->anterior = NULL;
    }

    free(temp);
    return valor;
}

void liberar_deque(Deque *d) {
    if (d == NULL) return;
    while (!deque_vazio(d)) {
        pop_front(d);
    }
    free(d);
}