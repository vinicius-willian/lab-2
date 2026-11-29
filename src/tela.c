#include "tela.h"

#include <stdio.h>

static const SDL_Color fundo = {13, 19, 32, 255};
static const SDL_Color painel = {24, 35, 53, 255};
static const SDL_Color branco = {236, 243, 254, 255};
static const SDL_Color suave = {166, 184, 208, 255};
static const SDL_Color verde = {87, 229, 182, 255};
static const SDL_Color azul = {117, 180, 255, 255};
static const SDL_Color alerta = {255, 158, 145, 255};

static void cor(SDL_Renderer *r, SDL_Color c)
{
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
}

static SDL_Color com_alfa(SDL_Color c, float a)
{
    if (a < 0)
        a = 0;
    if (a > 1)
        a = 1;
    c.a = (Uint8)(c.a * a);
    return c;
}

static void caixa(SDL_Renderer *r, float x, float y, float w, float h,
                  SDL_Color c)
{
    const SDL_FRect ret = {x, y, w, h};
    cor(r, c);
    SDL_RenderFillRect(r, &ret);
}

static void texto(SDL_Renderer *r, float x, float y, SDL_Color c,
                  const char *s)
{
    cor(r, c);
    SDL_RenderDebugText(r, x, y, s);
}

static void linha(SDL_Renderer *r, float x, float y, float ex, float ey)
{
    SDL_RenderLine(r, x, y, ex, ey);
}

static void seta(SDL_Renderer *r, float x, float y, float ex, float ey)
{
    linha(r, x, y, ex, ey);
    float dx = ex - x, dy = ey - y;
    float len = SDL_sqrtf(dx * dx + dy * dy);
    if (len < 1.0f)
        return;

    dx /= len;
    dy /= len;
    linha(r, ex, ey, ex - dx * 7 - dy * 4, ey - dy * 7 + dx * 4);
    linha(r, ex, ey, ex - dx * 7 + dy * 4, ey - dy * 7 - dx * 4);
}

EstadoVisual capturar(const Deque *deque)
{
    SDL_assert(deque->tamanho <= LIMITE_VISUAL);
    EstadoVisual estado = {0};
    const No *no = deque->inicio;

    for (size_t i = 0; i < deque->tamanho; ++i) {
        estado.itens[i] = (ItemVisual){no->id, no->valor};
        no = no->proximo;
    }

    estado.tamanho = deque->tamanho;
    return estado;
}

static float posicao(size_t i, size_t total)
{
    return LARGURA / 2.0f + ((float)i - ((float)total - 1) / 2) * 124;
}

static int achar(const EstadoVisual *estado, uint64_t id)
{
    for (size_t i = 0; i < estado->tamanho; ++i)
        if (estado->itens[i].id == id)
            return (int)i;
    return -1;
}

static float misturar(float de, float para, float p)
{
    return de + (para - de) * p;
}

static void ligacoes(SDL_Renderer *r, const float *x, size_t n, float alfa)
{
    if (!n || alfa <= 0.01f)
        return;

    SDL_Color proximo = com_alfa(verde, alfa);
    SDL_Color anterior = com_alfa(azul, alfa);

    cor(r, proximo);
    for (size_t i = 1; i < n; ++i)
        seta(r, x[i - 1] + 50, 286, x[i] - 50, 286);

    float primeiro = x[0], ultimo = x[n - 1];
    linha(r, ultimo + 22, 268, ultimo + 22, 226);
    linha(r, ultimo + 22, 226, primeiro - 22, 226);
    seta(r, primeiro - 22, 226, primeiro - 22, 268);

    cor(r, anterior);
    for (size_t i = 1; i < n; ++i)
        seta(r, x[i] - 50, 309, x[i - 1] + 50, 309);

    linha(r, primeiro - 22, 328, primeiro - 22, 370);
    linha(r, primeiro - 22, 370, ultimo + 22, 370);
    seta(r, ultimo + 22, 370, ultimo + 22, 328);
}

static void item(SDL_Renderer *r, ItemVisual item, float x, float y,
                 SDL_Color realce, float alfa)
{
    if (alfa <= 0.01f)
        return;

    char valor[32];
    snprintf(valor, sizeof valor, "%d", item.valor);
    caixa(r, x - 50, y - 30, 100, 60, com_alfa(realce, alfa));
    caixa(r, x - 48, y - 28, 96, 56, com_alfa(painel, alfa));
    texto(r, x - SDL_strlen(valor) * 4.0f, y - 4, com_alfa(branco, alfa), valor);
}

void desenhar(SDL_Renderer *r, Cena cena, const char *entrada,
              const char *mensagem, bool erro)
{
    const EstadoVisual *depois = cena.depois;
    const EstadoVisual *antes = cena.antes ? cena.antes : depois;
    float xa[LIMITE_VISUAL], xd[LIMITE_VISUAL];
    float p = cena.progresso;
    char tamanho[32];

    p = p * p * (3 - 2 * p);

    cor(r, fundo);
    SDL_RenderClear(r);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);

    caixa(r, 32, 32, 1056, 112, painel);
    texto(r, 56, 53, verde, "LABORATORIO DE PROGRAMACAO II");
    SDL_SetRenderScale(r, 2, 2);
    texto(r, 28, 39, branco, "Deque circular");
    SDL_SetRenderScale(r, 1, 1);
    texto(r, 56, 112, suave, "Lista duplamente encadeada");
    snprintf(tamanho, sizeof tamanho, "%zu / %d nos", depois->tamanho, LIMITE_VISUAL);
    texto(r, 974, 54, branco, tamanho);

    caixa(r, 32, 164, 1056, 264, painel);
    texto(r, 56, 186, verde, "proximo");
    texto(r, 138, 186, azul, "anterior");

    for (size_t i = 0; i < antes->tamanho; ++i)
        xa[i] = posicao(i, antes->tamanho);
    for (size_t i = 0; i < depois->tamanho; ++i)
        xd[i] = posicao(i, depois->tamanho);

    if (p < 1) {
        ligacoes(r, xa, antes->tamanho, 0.6f * (1 - SDL_min(1, p * 2)));
        ligacoes(r, xd, depois->tamanho, SDL_max(0, (p - 0.5f) * 2));
    } else {
        ligacoes(r, xd, depois->tamanho, 1);
    }

    for (size_t i = 0; i < antes->tamanho; ++i) {
        uint64_t id = antes->itens[i].id;
        if (achar(depois, id) < 0) {
            SDL_Color realce = id == cena.destaque ? alerta : suave;
            float saida = i == 0 ? -90 : 90;
            item(r, antes->itens[i], xa[i] + saida * p, 298, realce, 1 - p);
        }
    }

    for (size_t i = 0; i < depois->tamanho; ++i) {
        ItemVisual it = depois->itens[i];
        int j = achar(antes, it.id);
        float x;
        float alfa = 1;

        if (j >= 0) {
            x = misturar(xa[j], xd[i], p);
        } else {
            float fora = i == 0 ? xd[i] - 170 : xd[i] + 170;
            x = misturar(fora, xd[i], p);
            alfa = SDL_min(1, p * 2);
        }

        SDL_Color realce = it.id == cena.destaque ? verde : suave;
        item(r, it, x, 298, realce, alfa);
    }

    if (depois->tamanho == 1) {
        texto(r, xd[0] - 48, 395, com_alfa(branco, p), "INICIO = FIM");
    } else if (depois->tamanho) {
        texto(r, xd[0] - 24, 395, com_alfa(branco, p), "INICIO");
        texto(r, xd[depois->tamanho - 1] + 30, 395, com_alfa(branco, p), "FIM");
    } else {
        texto(r, 508, 294, suave, "Deque vazio");
    }

    caixa(r, 32, 448, 1056, 100, painel);
    texto(r, 56, 470, suave, "Valor");
    caixa(r, 112, 460, 150, 27, fundo);
    texto(r, 121, 470, branco, entrada[0] ? entrada : "digite um inteiro");
    texto(r, 288, 470, erro ? alerta : verde, mensagem);
    texto(r, 56, 507, branco, "A / D  Inserir no inicio / fim");
    texto(r, 355, 507, branco, "J / L  Remover do inicio / fim");
    texto(r, 677, 507, branco, "R  Limpar     Esc  Sair");
}
