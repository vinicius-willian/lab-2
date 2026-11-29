#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#include "tela.h"

typedef enum {
    INSERIR_INICIO, INSERIR_FIM, REMOVER_INICIO, REMOVER_FIM
} Operacao;

enum { DURACAO_ANIMACAO = 450 };

typedef struct {
    Deque deque;
    EstadoVisual antes, depois;
    uint64_t destaque;
    Uint64 inicio_animacao;
    float progresso;
    bool animando;
    char entrada[24];
    char mensagem[96];
    bool erro;
} App;

static const char *const nomes[] = {
    "Inserir no inicio", "Inserir no fim",
    "Remover do inicio", "Remover do fim"
};

static bool informar(App *app, const char *mensagem)
{
    app->erro = true;
    snprintf(app->mensagem, sizeof app->mensagem, "%s", mensagem);
    return false;
}

static bool executar(App *app, Operacao op)
{
    bool insercao = op == INSERIR_INICIO || op == INSERIR_FIM;
    Extremidade lado = op == INSERIR_INICIO || op == REMOVER_INICIO ? INICIO : FIM;
    int valor;

    if (app->animando)
        return informar(app, "Aguarde a animacao terminar.");

    if (insercao) {
        char *fim;
        errno = 0;
        long lido = strtol(app->entrada, &fim, 10);
        if (fim == app->entrada || *fim || errno == ERANGE ||
            lido < INT_MIN || lido > INT_MAX)
            return informar(app, "Digite um inteiro entre -2147483648 e 2147483647.");

        if (app->deque.tamanho == LIMITE_VISUAL)
            return informar(app, "Limite da tela: remova um no antes de inserir.");
        valor = (int)lido;
    } else if (!app->deque.tamanho) {
        return informar(app, "Deque vazio. Insira um valor primeiro.");
    }

    const No *alvo = lado == INICIO ? app->deque.inicio : app->deque.fim;
    app->antes = capturar(&app->deque);
    if (insercao) {
        if (!deque_inserir(&app->deque, lado, valor))
            return informar(app, "Nao foi possivel criar o no.");
        app->destaque = app->deque.ultimo_id;
        app->entrada[0] = '\0';
    } else {
        app->destaque = alvo->id;
        deque_remover(&app->deque, lado, &valor);
    }

    app->depois = capturar(&app->deque);
    app->erro = false;
    snprintf(app->mensagem, sizeof app->mensagem, "%s: %d", nomes[op], valor);
    app->inicio_animacao = SDL_GetTicks();
    app->progresso = 0;
    app->animando = true;
    return true;
}

static void ler_texto(App *app, const char *texto)
{
    size_t n = SDL_strlen(app->entrada);
    for (; *texto && n + 1 < sizeof app->entrada; ++texto) {
        if ((*texto >= '0' && *texto <= '9') || (*texto == '-' && n == 0))
            app->entrada[n++] = *texto;
    }
    app->entrada[n] = '\0';
}

static void tecla(App *app, SDL_Keycode tecla)
{
    switch (tecla) {
    case SDLK_A: executar(app, INSERIR_INICIO); break;
    case SDLK_D: executar(app, INSERIR_FIM); break;
    case SDLK_J: executar(app, REMOVER_INICIO); break;
    case SDLK_L: executar(app, REMOVER_FIM); break;
    case SDLK_BACKSPACE: {
        size_t n = SDL_strlen(app->entrada);
        if (n)
            app->entrada[n - 1] = '\0';
        break;
    }
    case SDLK_R:
        if (app->animando) {
            informar(app, "Aguarde a animacao terminar.");
            break;
        }
        deque_limpar(&app->deque);
        app->antes = app->depois = capturar(&app->deque);
        app->destaque = 0;
        app->progresso = 1;
        app->entrada[0] = '\0';
        app->erro = false;
        snprintf(app->mensagem, sizeof app->mensagem, "Deque limpo.");
        break;
    default: break;
    }
}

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
    SDL_StartTextInput(janela);
    App app = {.mensagem = "Digite um valor ou escolha uma operacao."};
    app.antes = app.depois = capturar(&app.deque);
    app.progresso = 1;
    bool aberto = true;

    while (aberto) {
        SDL_Event evento;
        while (SDL_PollEvent(&evento)) {
            if (evento.type == SDL_EVENT_QUIT ||
                (evento.type == SDL_EVENT_KEY_DOWN && evento.key.key == SDLK_ESCAPE)) {
                aberto = false;
            } else if (evento.type == SDL_EVENT_TEXT_INPUT) {
                ler_texto(&app, evento.text.text);
            } else if (evento.type == SDL_EVENT_KEY_DOWN && !evento.key.repeat) {
                tecla(&app, evento.key.key);
            }
        }

        if (app.animando) {
            float decorrido = (float)(SDL_GetTicks() - app.inicio_animacao);
            app.progresso = decorrido / DURACAO_ANIMACAO;
            if (app.progresso >= 1) {
                app.progresso = 1;
                app.animando = false;
            }
        }

        desenhar(r, (Cena){.antes = &app.antes, .depois = &app.depois,
                           .destaque = app.destaque, .progresso = app.progresso},
                 app.entrada, app.mensagem, app.erro);
        SDL_RenderPresent(r);
        SDL_Delay(8);
    }

    deque_limpar(&app.deque);
    SDL_StopTextInput(janela);
    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(janela);
    SDL_Quit();
    return 0;
}
