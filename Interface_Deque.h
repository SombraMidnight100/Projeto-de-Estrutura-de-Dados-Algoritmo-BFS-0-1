#ifndef DEQUE_H
#define DEQUE_H

// Ponteiro opaco: esconde a implementação interna da struct
typedef struct Deque Deque;

// Inicialização e destruição
Deque* criar_deque(void);
void liberar_deque(Deque *d);

// Operações de estado e manipulação (O(1))
int deque_vazio(const Deque *d);
void push_front(Deque *d, int dado);
void push_back(Deque *d, int dado);
int pop_front(Deque *d);

#endif