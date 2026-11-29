#ifndef DEQUE_H
#define DEQUE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct No {
    int valor;
    uint64_t id;
    struct No *proximo;
    struct No *anterior;
} No;

typedef struct {
    No *inicio;
    No *fim;
    size_t tamanho;
    uint64_t ultimo_id;
} Deque;

typedef enum { INICIO, FIM } Extremidade;

bool deque_inserir(Deque *deque, Extremidade lado, int valor);
bool deque_remover(Deque *deque, Extremidade lado, int *valor);
void deque_limpar(Deque *deque);

#endif
