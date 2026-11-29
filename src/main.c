#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "tela.h"

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    SDL_Window *janela = NULL;
    SDL_Renderer *r = NULL;

    if (!SDL_Init(SDL_INIT_VIDEO) ||
        !SDL_CreateWindowAndRenderer("Deque circular", LARGURA, ALTURA,
                                     0, &janela, &r)) {
        SDL_Log("Nao foi possivel abrir a janela: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_SetRenderVSync(r, 1);
    EstadoVisual vazio = {0};
    bool aberto = true;

    while (aberto) {
        SDL_Event evento;
        while (SDL_PollEvent(&evento)) {
            if (evento.type == SDL_EVENT_QUIT ||
                (evento.type == SDL_EVENT_KEY_DOWN &&
                 evento.key.key == SDLK_ESCAPE))
                aberto = false;
        }
        desenhar(r, (Cena){.depois = &vazio}, "", "Pronto", false);
        SDL_RenderPresent(r);
        SDL_Delay(8);
    }

    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(janela);
    SDL_Quit();
    return 0;
}
