#include "../src/deque.h"

#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

static void conferir(const Deque *deque, const int *modelo, size_t tamanho)
{
    assert(deque->tamanho == tamanho);
    if (tamanho == 0) {
        assert(!deque->inicio && !deque->fim);
        return;
    }

    assert(deque->inicio->anterior == deque->fim);
    assert(deque->fim->proximo == deque->inicio);

    const No *no = deque->inicio;
    for (size_t i = 0; i < tamanho; ++i) {
        assert(no && no->valor == modelo[i]);
        assert(no->proximo->anterior == no);
        assert(no->anterior->proximo == no);
        no = no->proximo;
        assert((no == deque->inicio) == (i + 1 == tamanho));
    }
}

int main(void)
{
    Deque deque = {0};
    int modelo[32] = {0};
    size_t tamanho = 0;
    uint32_t sorte = 75;

    for (int passo = 0; passo < 20000; ++passo) {
        sorte = sorte * UINT32_C(1664525) + UINT32_C(1013904223);
        Extremidade lado = (sorte >> 29) & 1 ? INICIO : FIM;
        if (tamanho < 32 && ((sorte >> 31) || passo == 0)) {
            int valor = passo % 5 == 0 ? INT_MIN : passo % 7 - 3;
            assert(deque_inserir(&deque, lado, valor));
            if (lado == INICIO) {
                memmove(modelo + 1, modelo, tamanho * sizeof *modelo);
                modelo[0] = valor;
            } else {
                modelo[tamanho] = valor;
            }
            ++tamanho;
        } else {
            int valor = 0;
            assert(deque_remover(&deque, lado, &valor) == (tamanho != 0));
            if (tamanho) {
                --tamanho;
                assert(valor == modelo[lado == INICIO ? 0 : tamanho]);
                if (lado == INICIO)
                    memmove(modelo, modelo + 1, tamanho * sizeof *modelo);
            }
        }
        conferir(&deque, modelo, tamanho);
    }

    deque_limpar(&deque);
    conferir(&deque, modelo, 0);
    puts("20.000 operacoes conferidas com o modelo.");
}
