/* Gera as imagens usadas no relatorio.
 *
 * O programa abre uma janela escondida, repete uma sequencia de operacoes no
 * deque e salva um BMP do estado final de cada uma. As imagens sao as mesmas
 * que aparecem na tela, porque usam a funcao desenhar() do jogo.
 *
 * Uso: capturas [pasta-de-saida]
 */
#include <SDL3/SDL.h>

#include <stdio.h>

#include "deque.h"
#include "tela.h"

typedef struct {
    bool inserir;
    Extremidade lado;
    int valor;
    const char *arquivo;
} Passo;

static const Passo roteiro[] = {
    {true, INICIO, 7, "01-inserir-inicio-7"},
    {true, INICIO, 3, "02-inserir-inicio-3"},
    {true, INICIO, 9, "03-inserir-inicio-9"},
    {true, FIM, 12, "04-inserir-fim-12"},
    {true, FIM, 5, "05-inserir-fim-5"},
    {true, FIM, 1, "06-inserir-fim-1"},
    {false, INICIO, 0, "07-remover-inicio-9"},
    {false, INICIO, 0, "08-remover-inicio-3"},
    {false, INICIO, 0, "09-remover-inicio-7"},
    {false, FIM, 0, "10-remover-fim-1"},
    {false, FIM, 0, "11-remover-fim-5"},
    {false, FIM, 0, "12-remover-fim-12"},
};

static bool salvar(SDL_Renderer *r, const char *pasta, const char *nome)
{
    char caminho[512];
    SDL_Surface *tela = SDL_RenderReadPixels(r, NULL);

    if (!tela)
        return false;

    snprintf(caminho, sizeof caminho, "%s/%s.bmp", pasta, nome);
    bool ok = SDL_SaveBMP(tela, caminho);
    SDL_DestroySurface(tela);
    return ok;
}

static void quadro(SDL_Renderer *r, const EstadoVisual *antes,
                   const EstadoVisual *depois, uint64_t destaque, float p,
                   const char *mensagem)
{
    Cena cena = {antes, depois, destaque, p};
    desenhar(r, cena, "", mensagem, false);
}

int main(int argc, char **argv)
{
    const char *pasta = argc > 1 ? argv[1] : "docs/capturas";
    SDL_Window *janela = NULL;
    SDL_Renderer *r = NULL;

    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
    if (!SDL_Init(SDL_INIT_VIDEO) ||
        !SDL_CreateWindowAndRenderer("capturas", LARGURA, ALTURA,
                                     SDL_WINDOW_HIDDEN, &janela, &r)) {
        SDL_Log("Falha ao iniciar o SDL: %s", SDL_GetError());
        return 1;
    }

    Deque deque = {0};
    EstadoVisual estado = capturar(&deque);
    char mensagem[96];

    for (size_t i = 0; i < SDL_arraysize(roteiro); ++i) {
        const Passo *p = &roteiro[i];
        EstadoVisual antes = estado;
        uint64_t destaque;
        int valor = p->valor;

        if (p->inserir) {
            deque_inserir(&deque, p->lado, p->valor);
            destaque = deque.ultimo_id;
            snprintf(mensagem, sizeof mensagem, "%s: %d",
                     p->lado == INICIO ? "Inserir no inicio" : "Inserir no fim",
                     p->valor);
        } else {
            destaque = p->lado == INICIO ? deque.inicio->id : deque.fim->id;
            deque_remover(&deque, p->lado, &valor);
            snprintf(mensagem, sizeof mensagem, "%s: %d",
                     p->lado == INICIO ? "Remover do inicio" : "Remover do fim",
                     valor);
        }

        estado = capturar(&deque);
        quadro(r, &antes, &estado, destaque, 1, mensagem);
        if (!salvar(r, pasta, p->arquivo))
            SDL_Log("Nao consegui salvar %s: %s", p->arquivo, SDL_GetError());
    }

    /* Duas imagens no meio da animacao, para o relatorio. */
    deque_limpar(&deque);
    for (int v = 1; v <= 3; ++v)
        deque_inserir(&deque, FIM, v);
    estado = capturar(&deque);
    {
        EstadoVisual antes = estado;
        deque_inserir(&deque, INICIO, 4);
        estado = capturar(&deque);
        quadro(r, &antes, &estado, deque.ultimo_id, 0.70f,
               "Inserir no inicio: 4");
        salvar(r, pasta, "13-animacao-insercao");
    }

    deque_limpar(&deque);
    for (int v = 1; v <= 4; ++v)
        deque_inserir(&deque, FIM, v);
    estado = capturar(&deque);
    {
        EstadoVisual antes = estado;
        uint64_t destaque = deque.fim->id;
        int valor;
        deque_remover(&deque, FIM, &valor);
        estado = capturar(&deque);
        quadro(r, &antes, &estado, destaque, 0.70f,
               "Remover do fim: 4");
        salvar(r, pasta, "14-animacao-remocao");
    }

    deque_limpar(&deque);
    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(janela);
    SDL_Quit();
    return 0;
}
