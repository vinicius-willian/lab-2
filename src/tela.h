#ifndef TELA_H
#define TELA_H

#include "deque.h"
#include <SDL3/SDL.h>

enum { LARGURA = 1120, ALTURA = 580, LIMITE_VISUAL = 8 };

typedef struct {
    uint64_t id;
    int valor;
} ItemVisual;

typedef struct {
    size_t tamanho;
    ItemVisual itens[LIMITE_VISUAL];
} EstadoVisual;

typedef struct {
    const EstadoVisual *antes;
    const EstadoVisual *depois;
    uint64_t destaque;
    float progresso;
} Cena;

EstadoVisual capturar(const Deque *deque);
void desenhar(SDL_Renderer *r, Cena cena, const char *entrada,
              const char *mensagem, bool erro);

#endif
