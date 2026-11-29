#include "deque.h"

#include <stdlib.h>

bool deque_inserir(Deque *deque, Extremidade lado, int valor)
{
    if (deque->ultimo_id == UINT64_MAX)
        return false;

    No *novo = malloc(sizeof *novo);
    if (!novo)
        return false;

    novo->valor = valor;
    novo->id = ++deque->ultimo_id;

    if (!deque->inicio) {
        novo->proximo = novo;
        novo->anterior = novo;
        deque->inicio = novo;
        deque->fim = novo;
    } else {
        // As duas insercoes ocupam a emenda entre o fim e o inicio.
        novo->proximo = deque->inicio;
        novo->anterior = deque->fim;
        deque->fim->proximo = novo;
        deque->inicio->anterior = novo;

        if (lado == INICIO)
            deque->inicio = novo;
        else
            deque->fim = novo;
    }

    ++deque->tamanho;
    return true;
}

bool deque_remover(Deque *deque, Extremidade lado, int *valor)
{
    No *alvo = lado == INICIO ? deque->inicio : deque->fim;
    if (!alvo)
        return false;

    if (valor)
        *valor = alvo->valor;

    if (deque->tamanho == 1) {
        deque->inicio = NULL;
        deque->fim = NULL;
    } else {
        alvo->anterior->proximo = alvo->proximo;
        alvo->proximo->anterior = alvo->anterior;

        if (lado == INICIO)
            deque->inicio = alvo->proximo;
        else
            deque->fim = alvo->anterior;
    }

    free(alvo);
    --deque->tamanho;
    return true;
}

void deque_limpar(Deque *deque)
{
    while (deque_remover(deque, INICIO, NULL)) {
    }
}
