#include "raylib.h"
#include <stdbool.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "listaEncadeada.h"

#define LARGURA_TELA     800
#define ALTURA_TELA      600
#define LARGURA_CANO     80
#define ESPACO_CANO      190
#define DISTANCIA_CANOS  250
#define VELOCIDADE_CANO  4.0f
#define GRAVIDADE        0.45f
#define FORCA_PULO       -8.0f
#define VEL_MAX_QUEDA    10.5f
#define SUAVIZA_ROTACAO  0.16f
#define NUM_SPRITES_PASSARO 13
#define ESCALA_PASSARO   0.4f
#define HITBOX_FATOR     0.85f
#define PASSARO_X        200.0f
#define MAX_HISTORICO    8

#define MARGEM_ABERTURA  60
#define ABERTURA_MIN     (ESPACO_CANO / 2 + MARGEM_ABERTURA)
#define ABERTURA_MAX     (ALTURA_TELA - ESPACO_CANO / 2 - MARGEM_ABERTURA)

#define ESCALA_CABECA    1.0f
#define LARGURA_CABECA   (LARGURA_CANO * ESCALA_CABECA)
#define OFFSET_CABECA    ((LARGURA_CABECA - LARGURA_CANO) / 2.0f)

#define NUM_CANOS        4

#define INCLINACAO_MIN   (-25.0f)
#define INCLINACAO_MAX   60.0f
#define FATOR_INCLINACAO 4.0f

#define RELOGIO_TAM        48.0f
#define RELOGIO_RAIO       22.0f
#define MACA_LARGURA       46.0f
#define MACA_ALTURA        50.0f
#define MACA_RAIO          20.0f
#define CHANCE_RELOGIO     7
#define CHANCE_DOURADA     4
#define CHANCE_FANTASMA    4
#define FANTASMA_LARGURA   36.0f
#define FANTASMA_ALTURA    52.0f
#define FANTASMA_RAIO      22.0f
#define DURACAO_FANTASMA   330
#define VELOCIDADE_FANTASMA 1.45f
#define NUM_RASTRO         6
#define CANOS_ENTRE_ITENS  2
#define DURACAO_FLASH      40
#define DURACAO_INVULNERAVEL 45
#define DURACAO_AVISO_QUEBRA 50
#define VELOCIDADE_FUNDO   1.0f
#define MACA_VARIACAO_Y    50
#define DURACAO_LENTIDAO   300
#define ESCALA_LENTA       0.5f
#define MAX_PARTICULAS     160

#define PONTOS_NOITE          25
#define PONTOS_VULCAO         50

#define ESPACO_MINIMO         150
#define PONTOS_ESPACO_MIN     70
#define ACELERACAO_POR_PONTO  0.025f
#define VEL_MAX_CANO          6.0f
#define VARIACAO_MAX_ABERTURA 170
#define PONTOS_MOVEIS         35
#define CHANCE_MOVEL          35
#define MARGEM_PERFEITO       24.0f
#define MAX_TEXTOS            10
#define DURACAO_AVISO_RECORDE 130
#define DURACAO_TRANSICAO     120
#define DURACAO_AVISO_CENARIO 150

#define COR_CONTORNO   (Color){  20,  24,  48, 255 }
#define COR_OURO       (Color){ 255, 215,   0, 255 }
#define COR_OURO_CLARO (Color){ 255, 240, 150, 255 }
#define COR_OURO_ESC   (Color){ 120,  60,   0, 255 }
#define COR_CIANO      (Color){  90, 220, 255, 255 }
#define COR_CIANO_ESC  (Color){  10,  60, 110, 255 }
#define COR_AZUL       (Color){  40, 130, 255, 255 }
#define COR_PRATA      (Color){ 205, 212, 225, 255 }
#define COR_BRONZE     (Color){ 215, 140,  70, 255 }
#define COR_NOITE      (Color){ 160, 195, 255, 255 }
#define COR_NOITE_ESC  (Color){  10,  20,  60, 255 }
#define COR_LAVA       (Color){ 255, 130,  30, 255 }
#define COR_LAVA_ESC   (Color){  90,  15,   0, 255 }
#define COR_FANTASMA   (Color){ 200, 185, 255, 255 }
#define COR_FANTASMA_ESC (Color){ 40,  20,  90, 255 }

#define NUM_PALETA(p)  ((int)(sizeof(p) / sizeof((p)[0])))

static const Color PALETA_RELOGIO[] = {
    { 90, 220, 255, 255 }, { 160, 235, 255, 255 }, { 255, 255, 255, 255 }, { 70, 140, 255, 255 }
};
static const Color PALETA_FANTASMA[] = {
    { 200, 185, 255, 255 }, { 235, 230, 255, 255 }, { 255, 255, 255, 255 }, { 150, 120, 240, 255 }
};
static const Color PALETA_OURO[] = {
    { 255, 215, 0, 255 }, { 255, 240, 140, 255 }, { 255, 255, 255, 255 }, { 255, 170, 30, 255 }
};

typedef enum { MENU, JOGANDO, PAUSADO, GAMEOVER } EstadoJogo;
typedef enum { BIRD_PARADO, BIRD_VOANDO, BIRD_MORTO } BirdState;
typedef enum { CENARIO_DIA, CENARIO_NOITE, CENARIO_VULCAO, NUM_CENARIOS } Cenario;
typedef enum { VISUAL_TRONCO, VISUAL_VULCAO, NUM_VISUAIS } TipoVisualCano;

typedef enum { ITEM_RELOGIO, ITEM_DOURADA, ITEM_FANTASMA } TipoItem;

typedef struct {
    Vector2 posicao;
    float velocidadeY;
    float rotacao;
    BirdState estado;
} Passaro;

typedef struct {
    float x;
    float aberturaY;
    bool passou;
    bool temItem;
    int item;
    bool atravessado;
    float macaY;
    float itemOffset;
    float espaco;
    float baseY;
    float amplitude;
    float fase;
    int visual;
} Cano;

typedef enum {
    PART_FAISCA,
    PART_QUADRADO,
    PART_ESTILHACO,
    PART_ESTRELA,
    PART_ANEL
} TipoParticula;

typedef struct {
    TipoParticula tipo;
    Vector2 pos;
    Vector2 vel;
    int vida;
    int vidaMax;
    float tamanho;
    float rotacao;
    float velRot;
    Color cor;
} Particula;

typedef struct {
    Texture2D tex;
    Rectangle origem;
    float largura;
    float altura;
    float offset;
    float alturaAba;
} PontaCano;

typedef struct {
    Texture2D corpo;
    Rectangle origemCorpo;
    PontaCano cima;
    PontaCano baixo;
} VisualCano;

typedef struct {
    Texture2D passaro[NUM_SPRITES_PASSARO];

    Vector2 hitOffset[NUM_SPRITES_PASSARO];
    float   hitRaio[NUM_SPRITES_PASSARO];
    VisualCano canos[NUM_VISUAIS];
    Texture2D relogio;
    Texture2D dourada;
    Texture2D fantasma;
    Rectangle origemFantasma;
    Texture2D fundos[NUM_CENARIOS];
    float larguraFundo[NUM_CENARIOS];
} Recursos;

typedef struct {
    EstadoJogo estado;
    Passaro passaro;
    Cano canos[NUM_CANOS];
    int pontos;
    bool pontuacaoRegistrada;
    int lentidao;
    int flashRelogio;
    int flashDourado;
    bool escudo;
    int invulneravel;
    int quebraEscudo;
    float tempoAnim;
    bool mostrarHitbox;
    float fundoX[NUM_CENARIOS];
    int cenario;
    int cenarioAnterior;
    int transicao;
    int avisoCenario;
    float vento;
    int ventoTempo;
    int proximoVento;
    struct { Vector2 pos; float fase; bool ativo; } vagalumes[4];
    int proximoVagalume;
    struct { Vector2 pos; float vy; int aviso; bool ativo; } meteoros[3];
    int proximoMeteoro;
    int canosSemItem;
    int fantasma;
    int flashFantasma;
    Vector2 rastro[NUM_RASTRO];
    bool aguardando;
    float tremor;
    int combo;
    int melhorCombo;
    int pulsoPontos;
    int recordeInicial;
    bool novoRecorde;
    int avisoRecorde;
    float ultimaAbertura;
    struct { Vector2 pos; int vida; char txt[32]; Color cor; int tam; } textos[MAX_TEXTOS];
    Particula particulas[MAX_PARTICULAS];
    Node *lista;
    Recursos res;
} Jogo;

static char imagensFaltando[1024] = "";

static Texture2D carregarTextura(const char *nome)
{
    Texture2D tex = LoadTexture(TextFormat("%s../imagens/%s", GetApplicationDirectory(), nome));
    if (tex.id == 0) tex = LoadTexture(TextFormat("../imagens/%s", nome));
    if (tex.id == 0) {
        TraceLog(LOG_ERROR, "Nao foi possivel abrir a imagem: %s", nome);
        size_t usado = strlen(imagensFaltando);
        snprintf(imagensFaltando + usado, sizeof(imagensFaltando) - usado, "- %s\n", nome);
    }
    return tex;
}

static void mostrarErroImagens(void)
{
    while (!WindowShouldClose() && !IsKeyPressed(KEY_ESCAPE) && !IsKeyPressed(KEY_ENTER)) {
        BeginDrawing();
        ClearBackground((Color){ 25, 10, 15, 255 });
        DrawText("ERRO AO CARREGAR IMAGENS", 40, 40, 32, (Color){ 255, 90, 90, 255 });
        DrawText("Estas imagens nao abriram (confira o nome, a pasta ../imagens", 40, 95, 18, RAYWHITE);
        DrawText("e se o arquivo e PNG de verdade, nao JPG/WEBP renomeado):", 40, 120, 18, RAYWHITE);
        DrawText(imagensFaltando, 60, 165, 20, (Color){ 255, 215, 0, 255 });
        DrawText("ESC ou ENTER - fechar", 40, ALTURA_TELA - 50, 20, LIGHTGRAY);
        EndDrawing();
    }
}

static Image carregarImagem(const char *nome)
{
    Image img = LoadImage(TextFormat("%s../imagens/%s", GetApplicationDirectory(), nome));
    if (img.data == NULL) img = LoadImage(TextFormat("../imagens/%s", nome));
    return img;
}

static void calcularHitboxSprite(const char *nome, Texture2D tex, Vector2 *offset, float *raio)
{
    Image img = carregarImagem(nome);

    *offset = (Vector2){0, 0};
    *raio = 20.0f;
    if (img.data == NULL) return;

    Color *px = LoadImageColors(img);
    double somaX = 0, somaY = 0;
    int total = 0;
    for (int y = 0; y < img.height; y++) {
        for (int x = 0; x < img.width; x++) {
            if (px[y * img.width + x].a > 40) { somaX += x; somaY += y; total++; }
        }
    }
    if (total > 0) {
        float cx = (float)(somaX / total) - tex.width  / 2.0f;
        float cy = (float)(somaY / total) - tex.height / 2.0f;
        offset->x = -cx * ESCALA_PASSARO;
        offset->y =  cy * ESCALA_PASSARO;
        *raio = HITBOX_FATOR * sqrtf((float)total / PI) * ESCALA_PASSARO;
    }
    UnloadImageColors(px);
    UnloadImage(img);
}

static int larguraLinha(const Color *px, int larguraImg, int y, int x0, int x1)
{
    int esq = -1, dir = -1;
    for (int x = x0; x < x1; x++) {
        if (px[y * larguraImg + x].a > 40) { if (esq < 0) esq = x; dir = x; }
    }
    return (esq < 0) ? 0 : dir - esq + 1;
}

static void medirPontaRecortada(PontaCano *p, const char *nome, bool pescocoEmCima)
{
    Image img = carregarImagem(nome);
    p->origem = (Rectangle){0, 0, (float)p->tex.width, (float)p->tex.height};
    float escala = LARGURA_CANO / (float)p->tex.width;
    int linhasAba = p->tex.height;

    if (img.data != NULL) {
        Rectangle rec = GetImageAlphaBorder(img, 0.15f);
        if (rec.width > 0 && rec.height > 0) {
            Color *px = LoadImageColors(img);
            int x0 = (int)rec.x, x1 = (int)(rec.x + rec.width);
            int y0 = (int)rec.y, y1 = (int)(rec.y + rec.height);
            int pescoco = larguraLinha(px, img.width, pescocoEmCima ? y0 : y1 - 1, x0, x1);
            if (pescoco <= 0) pescoco = x1 - x0;

            linhasAba = 0;
            for (int y = y0; y < y1; y++)
                if (larguraLinha(px, img.width, y, x0, x1) > pescoco + 1) linhasAba++;

            p->origem = rec;
            escala = LARGURA_CANO / (float)pescoco;
            UnloadImageColors(px);
        }
        UnloadImage(img);
    }

    p->largura   = roundf(p->origem.width  * escala);
    p->altura    = roundf(p->origem.height * escala);
    p->offset    = roundf((p->largura - LARGURA_CANO) / 2.0f);
    p->alturaAba = linhasAba * escala;
}

static Rectangle recorteAlfa(const char *nome, Texture2D tex)
{
    /* Remove bordas transparentes do PNG: sao elas que criavam frestas
       entre os ladrilhos do tronco e entre a ponta e o corpo. */
    Rectangle rec = {0, 0, (float)tex.width, (float)tex.height};
    Image img = carregarImagem(nome);
    if (img.data != NULL) {
        Rectangle r = GetImageAlphaBorder(img, 0.15f);
        if (r.width > 0 && r.height > 0) rec = r;
        UnloadImage(img);
    }
    return rec;
}

static void medirPontaInteira(PontaCano *p, const char *nome)
{
    p->origem    = recorteAlfa(nome, p->tex);
    float escala = LARGURA_CABECA / p->origem.width;
    p->largura   = LARGURA_CABECA;
    p->altura    = roundf(p->origem.height * escala);
    p->offset    = OFFSET_CABECA;
    p->alturaAba = p->altura;
}

static bool carregarVisualCano(VisualCano *v, const char *corpo, const char *cima,
                               const char *baixo, bool recortar)
{
    v->corpo     = carregarTextura(corpo);
    v->cima.tex  = carregarTextura(cima);
    v->baixo.tex = carregarTextura(baixo);
    if (v->corpo.id == 0 || v->cima.tex.id == 0 || v->baixo.tex.id == 0) return false;

    /* Filtro POINT em todos os visuais: com o filtro bilinear padrao a
       textura "vaza" nas bordas e aparecem linhas entre os ladrilhos. */
    SetTextureFilter(v->corpo, TEXTURE_FILTER_POINT);
    SetTextureFilter(v->cima.tex, TEXTURE_FILTER_POINT);
    SetTextureFilter(v->baixo.tex, TEXTURE_FILTER_POINT);
    SetTextureWrap(v->corpo, TEXTURE_WRAP_CLAMP);
    SetTextureWrap(v->cima.tex, TEXTURE_WRAP_CLAMP);
    SetTextureWrap(v->baixo.tex, TEXTURE_WRAP_CLAMP);

    v->origemCorpo = recorteAlfa(corpo, v->corpo);
    if (recortar) {
        medirPontaRecortada(&v->cima,  cima,  true);
        medirPontaRecortada(&v->baixo, baixo, false);
    } else {
        medirPontaInteira(&v->cima,  cima);
        medirPontaInteira(&v->baixo, baixo);
    }
    return true;
}

static float maiorOffset(const VisualCano *v)
{
    return (v->cima.offset > v->baixo.offset) ? v->cima.offset : v->baixo.offset;
}

static bool carregarRecursos(Recursos *r)
{
    bool passaroOk = true;
    for (int i = 0; i < NUM_SPRITES_PASSARO; i++) {
        const char *nome = TextFormat("sprite_%02d.png", i + 1);
        r->passaro[i] = carregarTextura(nome);
        SetTextureFilter(r->passaro[i], TEXTURE_FILTER_POINT);
        if (r->passaro[i].id == 0) { passaroOk = false; continue; }
        calcularHitboxSprite(nome, r->passaro[i], &r->hitOffset[i], &r->hitRaio[i]);
    }
    bool troncoOk = carregarVisualCano(&r->canos[VISUAL_TRONCO],
                                       "sprite-1-1.png", "sprite-1-2.png", "sprite-1-3.png", false);
    bool vulcaoOk = carregarVisualCano(&r->canos[VISUAL_VULCAO],
                                       "sprite-1-1-vulcao.png", "sprite-1-2-vulcao.png",
                                       "sprite-1-3-vulcao.png", true);
    r->relogio       = carregarTextura("relogio.png");
    r->dourada       = carregarTextura("dourada.png");
    r->fantasma      = carregarTextura("fantasminha.png");
    r->fundos[CENARIO_DIA]    = carregarTextura("background.png");
    r->fundos[CENARIO_NOITE]  = carregarTextura("background2.png");
    r->fundos[CENARIO_VULCAO] = carregarTextura("background3.png");

    bool fundosOk = true;
    for (int i = 0; i < NUM_CENARIOS; i++) if (r->fundos[i].id == 0) fundosOk = false;

    if (!passaroOk || !troncoOk || !vulcaoOk || !fundosOk ||
        r->relogio.id == 0 || r->dourada.id == 0 || r->fantasma.id == 0)
    {
        return false;
    }

    for (int i = 0; i < NUM_CENARIOS; i++) {
        SetTextureFilter(r->fundos[i], TEXTURE_FILTER_POINT);
        r->larguraFundo[i] = r->fundos[i].width * ((float)ALTURA_TELA / (float)r->fundos[i].height);
    }
    SetTextureFilter(r->dourada, TEXTURE_FILTER_POINT);
    SetTextureFilter(r->relogio, TEXTURE_FILTER_POINT);
    SetTextureFilter(r->fantasma, TEXTURE_FILTER_POINT);
    r->origemFantasma = (Rectangle){0, 0, (float)r->fantasma.width, (float)r->fantasma.height};
    Image imgFantasma = carregarImagem("fantasminha.png");
    if (imgFantasma.data != NULL) {
        Rectangle rec = GetImageAlphaBorder(imgFantasma, 0.1f);
        if (rec.width > 0 && rec.height > 0) r->origemFantasma = rec;
        UnloadImage(imgFantasma);
    }
    return true;
}

static void descarregarRecursos(Recursos *r)
{
    for (int i = 0; i < NUM_SPRITES_PASSARO; i++) UnloadTexture(r->passaro[i]);
    for (int i = 0; i < NUM_VISUAIS; i++) {
        UnloadTexture(r->canos[i].corpo);
        UnloadTexture(r->canos[i].cima.tex);
        UnloadTexture(r->canos[i].baixo.tex);
    }
    UnloadTexture(r->relogio);
    UnloadTexture(r->dourada);
    UnloadTexture(r->fantasma);
    for (int i = 0; i < NUM_CENARIOS; i++) UnloadTexture(r->fundos[i]);
}

static float aleatorio(float minimo, float maximo);

static float sortearAbertura(Jogo *j)
{
    float minimo = fmaxf((float)ABERTURA_MIN, j->ultimaAbertura - VARIACAO_MAX_ABERTURA);
    float maximo = fminf((float)ABERTURA_MAX, j->ultimaAbertura + VARIACAO_MAX_ABERTURA);
    float a = (float)GetRandomValue((int)minimo, (int)maximo);
    j->ultimaAbertura = a;
    return a;
}

static float espacoAtual(int pontos)
{
    int p = (pontos > PONTOS_ESPACO_MIN) ? PONTOS_ESPACO_MIN : pontos;
    return ESPACO_CANO - (ESPACO_CANO - ESPACO_MINIMO) * (float)p / PONTOS_ESPACO_MIN;
}

static float velocidadeAtual(int pontos)
{
    return fminf(VELOCIDADE_CANO + pontos * ACELERACAO_POR_PONTO, VEL_MAX_CANO);
}

static int cenarioPorPontos(int pontos)
{
    if (pontos >= PONTOS_VULCAO) return CENARIO_VULCAO;
    if (pontos >= PONTOS_NOITE)  return CENARIO_NOITE;
    return CENARIO_DIA;
}

static int visualDoCenario(int cenario)
{
    return (cenario == CENARIO_VULCAO) ? VISUAL_VULCAO : VISUAL_TRONCO;
}

static void sortearCano(Jogo *j, Cano *c)
{
    c->espaco = espacoAtual(j->pontos);
    c->baseY = sortearAbertura(j);
    c->amplitude = 0.0f;
    c->fase = aleatorio(0.0f, 2.0f * PI);
    if (j->pontos >= PONTOS_MOVEIS && GetRandomValue(1, 100) <= CHANCE_MOVEL) {
        c->amplitude = (float)GetRandomValue(25, 55);
        c->baseY = fminf(fmaxf(c->baseY, ABERTURA_MIN + c->amplitude), ABERTURA_MAX - c->amplitude);
    }
    c->aberturaY = c->baseY + sinf(c->fase) * c->amplitude;
    c->passou = false;
    c->atravessado = false;
    c->visual = visualDoCenario(j->cenario);

    int sorteio = GetRandomValue(1, 100);
    c->temItem = j->canosSemItem >= CANOS_ENTRE_ITENS &&
                 sorteio <= CHANCE_RELOGIO + CHANCE_DOURADA + CHANCE_FANTASMA;
    if (sorteio <= CHANCE_RELOGIO)                       c->item = ITEM_RELOGIO;
    else if (sorteio <= CHANCE_RELOGIO + CHANCE_DOURADA) c->item = ITEM_DOURADA;
    else                                                 c->item = ITEM_FANTASMA;
    c->itemOffset = (float)GetRandomValue(-MACA_VARIACAO_Y, MACA_VARIACAO_Y);
    c->macaY = c->aberturaY + c->itemOffset;
    j->canosSemItem = c->temItem ? 0 : j->canosSemItem + 1;
}

static void trocarCenario(Jogo *j, int novo)
{
    j->cenarioAnterior = j->cenario;
    j->cenario = novo;
    j->transicao = DURACAO_TRANSICAO;
    j->avisoCenario = DURACAO_AVISO_CENARIO;

    for (int i = 0; i < NUM_CANOS; i++) {
        Cano *c = &j->canos[i];
        if (c->x - maiorOffset(&j->res.canos[c->visual]) > LARGURA_TELA)
            c->visual = visualDoCenario(novo);
    }
}

static void reiniciarJogo(Jogo *j)
{
    j->passaro.posicao = (Vector2){PASSARO_X, ALTURA_TELA / 2.0f};
    j->passaro.velocidadeY = 0;
    j->passaro.rotacao = 0;
    j->passaro.estado = BIRD_PARADO;
    j->pontos = 0;
    j->ultimaAbertura = ALTURA_TELA / 2.0f;

    j->cenario = CENARIO_DIA;
    j->cenarioAnterior = CENARIO_DIA;
    j->transicao = 0;
    j->avisoCenario = 0;
    j->canosSemItem = CANOS_ENTRE_ITENS;

    for (int i = 0; i < NUM_CANOS; i++) {
        j->canos[i].x = 600 + i * DISTANCIA_CANOS;
        sortearCano(j, &j->canos[i]);
    }
    j->lentidao = 0;
    j->flashRelogio = 0;
    j->flashDourado = 0;
    j->escudo = false;
    j->invulneravel = 0;
    j->quebraEscudo = 0;
    j->tempoAnim = 0;
    j->fantasma = 0;
    j->flashFantasma = 0;
    for (int i = 0; i < NUM_RASTRO; i++) j->rastro[i] = j->passaro.posicao;
    j->aguardando = true;
    j->tremor = 0;
    j->combo = 0;
    j->melhorCombo = 0;
    j->pulsoPontos = 0;
    j->novoRecorde = false;
    j->avisoRecorde = 0;
    for (int i = 0; i < MAX_TEXTOS; i++) j->textos[i].vida = 0;
    for (int i = 0; i < MAX_PARTICULAS; i++) j->particulas[i].vida = 0;
    j->pontuacaoRegistrada = false;
    j->vento = 0;
    j->ventoTempo = 0;
    j->proximoVento = 300;
    j->proximoVagalume = 90;
    j->proximoMeteoro = 120;
    for (int i = 0; i < 4; i++) j->vagalumes[i].ativo = false;
    for (int i = 0; i < 3; i++) j->meteoros[i].ativo = false;
}

static int estatisticas(Node *lista, int *recorde);

static void iniciarPartida(Jogo *j)
{
    reiniciarJogo(j);
    estatisticas(j->lista, &j->recordeInicial);
    j->estado = JOGANDO;
}

static void textoFlutuante(Jogo *j, Vector2 pos, const char *txt, Color cor, int tam)
{
    for (int i = 0; i < MAX_TEXTOS; i++) {
        if (j->textos[i].vida > 0) continue;
        j->textos[i].pos = pos;
        j->textos[i].vida = 50;
        j->textos[i].cor = cor;
        j->textos[i].tam = tam;
        snprintf(j->textos[i].txt, sizeof(j->textos[i].txt), "%s", txt);
        return;
    }
}

static void finalizarPartida(Jogo *j)
{
    j->passaro.estado = BIRD_MORTO;
    j->estado = GAMEOVER;
    j->tremor = 12.0f;
    if (j->pontos > j->recordeInicial && j->pontos > 0) j->novoRecorde = true;
    if (!j->pontuacaoRegistrada && j->lista != NULL) {
        inserir_ordenado(j->lista, j->pontos);
        j->pontuacaoRegistrada = true;
    }
}

static int estatisticas(Node *lista, int *recorde)
{
    int total = 0;
    *recorde = 0;
    if (lista == NULL) return 0;

    for (Node *n = lista->next; n != NULL; n = n->next) {
        if (n->data > *recorde) *recorde = n->data;
        total++;
    }
    return total;
}

static int escolherFrame(const Jogo *j)
{
    const Passaro *p = &j->passaro;
    if (p->estado == BIRD_MORTO) return 12;
    if (p->estado == BIRD_VOANDO) {
        int f = (int)(j->tempoAnim / 2.0f);
        return (f > 7 ? 7 : f) + 2;
    }
    int alterna = ((int)(j->tempoAnim / 10.0f)) % 2;
    return (p->velocidadeY < 2.0f) ? alterna : 10 + alterna;
}

static float alvoRotacao(const Jogo *j)
{
    float rotacao = j->passaro.velocidadeY * FATOR_INCLINACAO;
    if (rotacao < INCLINACAO_MIN) rotacao = INCLINACAO_MIN;
    if (rotacao > INCLINACAO_MAX) rotacao = INCLINACAO_MAX;
    return rotacao;
}

static float calcularRotacao(const Jogo *j)
{
    return j->passaro.rotacao;
}

static void obterHitbox(const Jogo *j, Vector2 *centro, float *raio)
{
    int f = escolherFrame(j);
    float a = calcularRotacao(j) * DEG2RAD;
    Vector2 o = j->res.hitOffset[f];

    centro->x = j->passaro.posicao.x + o.x * cosf(a) - o.y * sinf(a);
    centro->y = j->passaro.posicao.y + o.x * sinf(a) + o.y * cosf(a);
    *raio = j->res.hitRaio[f];
}

static bool colideComCano(const Jogo *j, const Cano *c)
{
    const VisualCano *v = &j->res.canos[c->visual];
    const float yCimaFim  = c->aberturaY - c->espaco / 2.0f;
    const float yBaixoIni = c->aberturaY + c->espaco / 2.0f;

    const Rectangle partes[4] = {
        { c->x, 0, LARGURA_CANO, yCimaFim },
        { c->x - v->cima.offset, yCimaFim - v->cima.alturaAba,
          v->cima.largura, v->cima.alturaAba },
        { c->x, yBaixoIni, LARGURA_CANO, ALTURA_TELA - yBaixoIni },
        { c->x - v->baixo.offset, yBaixoIni,
          v->baixo.largura, v->baixo.alturaAba },
    };

    Vector2 centro; float raio;
    obterHitbox(j, &centro, &raio);

    for (int i = 0; i < 4; i++) {
        if (CheckCollisionCircleRec(centro, raio, partes[i]))
            return true;
    }
    return false;
}

static float aleatorio(float minimo, float maximo)
{
    return minimo + (maximo - minimo) * (GetRandomValue(0, 1000) / 1000.0f);
}

static float raioAura(float raioHitbox, float extra)
{
    return raioHitbox * 1.5f + extra;
}

static void emitirParticula(Jogo *j, TipoParticula tipo, Vector2 pos, Vector2 vel,
                            int vida, float tamanho, Color cor)
{
    for (int i = 0; i < MAX_PARTICULAS; i++) {
        Particula *q = &j->particulas[i];
        if (q->vida > 0) continue;
        q->tipo = tipo;
        q->pos = pos;
        q->vel = vel;
        q->vida = vida;
        q->vidaMax = vida;
        q->tamanho = tamanho;
        q->cor = cor;
        q->rotacao = aleatorio(0.0f, 90.0f);
        q->velRot = aleatorio(-6.0f, 6.0f);
        return;
    }
}

static void explosao(Jogo *j, Vector2 centro, TipoParticula tipo, int quantidade,
                     float velMin, float velMax, float tamMin, float tamMax,
                     int vidaMin, int vidaMax, const Color *paleta, int tamPaleta)
{
    for (int i = 0; i < quantidade; i++) {
        float ang = aleatorio(0.0f, 2.0f * PI);
        float vel = aleatorio(velMin, velMax);
        emitirParticula(j, tipo, centro,
                        (Vector2){ cosf(ang) * vel, sinf(ang) * vel },
                        GetRandomValue(vidaMin, vidaMax),
                        aleatorio(tamMin, tamMax),
                        paleta[GetRandomValue(0, tamPaleta - 1)]);
    }
}

static void onda(Jogo *j, Vector2 centro, float raioFinal, int vida, Color cor)
{
    emitirParticula(j, PART_ANEL, centro, (Vector2){0, 0}, vida, raioFinal, cor);
}

static void efeitoColetarRelogio(Jogo *j, Vector2 p)
{
    explosao(j, p, PART_FAISCA,   16, 1.5f, 4.5f, 2.5f, 4.5f, 25, 45, PALETA_RELOGIO, NUM_PALETA(PALETA_RELOGIO));
    explosao(j, p, PART_QUADRADO, 10, 1.0f, 3.0f, 3.0f, 5.0f, 30, 50, PALETA_RELOGIO, NUM_PALETA(PALETA_RELOGIO));
    explosao(j, p, PART_ESTRELA,   4, 0.5f, 1.8f, 7.0f, 11.0f, 25, 40, PALETA_RELOGIO, NUM_PALETA(PALETA_RELOGIO));
    onda(j, p, 80.0f, 30, (Color){ 160, 235, 255, 255 });
    onda(j, p, 50.0f, 22, WHITE);
}

static void efeitoColetarDourada(Jogo *j, Vector2 p)
{
    explosao(j, p, PART_FAISCA,  24, 2.0f, 6.0f, 3.0f, 5.0f, 30, 55, PALETA_OURO, NUM_PALETA(PALETA_OURO));
    explosao(j, p, PART_ESTRELA,  8, 1.0f, 3.5f, 8.0f, 13.0f, 35, 55, PALETA_OURO, NUM_PALETA(PALETA_OURO));
    onda(j, p, 90.0f, 34, (Color){ 255, 225, 90, 255 });
    onda(j, p, 55.0f, 24, WHITE);
}

static void efeitoColetarFantasma(Jogo *j, Vector2 p)
{
    explosao(j, p, PART_QUADRADO, 18, 1.0f, 4.0f, 3.0f, 6.0f, 30, 55, PALETA_FANTASMA, NUM_PALETA(PALETA_FANTASMA));
    explosao(j, p, PART_FAISCA,   14, 2.0f, 5.0f, 2.5f, 4.0f, 25, 40, PALETA_FANTASMA, NUM_PALETA(PALETA_FANTASMA));
    explosao(j, p, PART_ESTRELA,   5, 0.5f, 2.0f, 7.0f, 11.0f, 25, 40, PALETA_FANTASMA, NUM_PALETA(PALETA_FANTASMA));
    onda(j, p, 95.0f, 34, COR_FANTASMA);
    onda(j, p, 55.0f, 24, WHITE);
}

static void efeitoQuebraEscudo(Jogo *j, Vector2 centro, float raio)
{
    explosao(j, centro, PART_ESTILHACO, 20, 2.0f, 5.5f, 4.0f, 8.0f, 35, 55, PALETA_OURO, NUM_PALETA(PALETA_OURO));
    explosao(j, centro, PART_FAISCA,    14, 2.0f, 6.0f, 2.5f, 4.5f, 20, 35, PALETA_OURO, NUM_PALETA(PALETA_OURO));
    onda(j, centro, raioAura(raio, 8.0f) * 2.2f, 26, COR_OURO_CLARO);
    j->quebraEscudo = DURACAO_AVISO_QUEBRA;
}

static bool absorverDano(Jogo *j, Vector2 centro, float raio)
{
    if (j->invulneravel > 0) return true;
    if (!j->escudo) return false;

    j->escudo = false;
    j->invulneravel = DURACAO_INVULNERAVEL;
    j->tremor = 7.0f;
    efeitoQuebraEscudo(j, centro, raio);
    return true;
}

static void atualizarParticulas(Jogo *j)
{
    for (int i = 0; i < MAX_PARTICULAS; i++) {
        Particula *q = &j->particulas[i];
        if (q->vida <= 0) continue;

        q->pos.x += q->vel.x;
        q->pos.y += q->vel.y;
        q->rotacao += q->velRot;

        if (q->tipo == PART_ESTILHACO) {
            q->vel.y += 0.12f;
        } else if (q->tipo == PART_FAISCA) {
            q->vel.x *= 0.96f;
            q->vel.y *= 0.96f;
        }
        q->vida--;
    }

    Vector2 c; float r;
    obterHitbox(j, &c, &r);

    if (j->lentidao > 0) {
        float raio = raioAura(r, 14.0f);

        if (j->lentidao % 4 == 0) {
            float ang = aleatorio(0.0f, 2.0f * PI);
            float dist = aleatorio(r, raio + 10.0f);
            emitirParticula(j, PART_QUADRADO,
                            (Vector2){ c.x + cosf(ang) * dist, c.y + sinf(ang) * dist },
                            (Vector2){ aleatorio(-1.2f, -0.4f), aleatorio(-0.6f, 0.2f) },
                            GetRandomValue(30, 50), aleatorio(3.0f, 5.0f),
                            PALETA_RELOGIO[GetRandomValue(0, NUM_PALETA(PALETA_RELOGIO) - 1)]);
        }
        if (j->lentidao % 15 == 0) {
            float ang = aleatorio(0.0f, 2.0f * PI);
            emitirParticula(j, PART_ESTRELA,
                            (Vector2){ c.x + cosf(ang) * raio, c.y + sinf(ang) * raio },
                            (Vector2){ -0.4f, -0.3f }, 28, aleatorio(6.0f, 9.0f),
                            GetRandomValue(0, 1) ? WHITE : COR_CIANO);
        }
        if (j->lentidao % 40 == 0) onda(j, c, raio + 28.0f, 40, COR_CIANO);
    }

    if (j->fantasma > 0 && j->estado == JOGANDO) {
        if (j->fantasma % 3 == 0) {
            emitirParticula(j, PART_QUADRADO,
                            (Vector2){ c.x - r * 0.6f + aleatorio(-6, 6), c.y + aleatorio(-r, r) },
                            (Vector2){ aleatorio(-3.0f, -1.5f), aleatorio(-0.5f, 0.5f) },
                            GetRandomValue(20, 35), aleatorio(3.0f, 6.0f),
                            PALETA_FANTASMA[GetRandomValue(0, NUM_PALETA(PALETA_FANTASMA) - 1)]);
        }
        if (j->fantasma % 4 == 0) {
            emitirParticula(j, PART_FAISCA,
                            (Vector2){ LARGURA_TELA + 20.0f, aleatorio(20.0f, ALTURA_TELA - 20.0f) },
                            (Vector2){ aleatorio(-16.0f, -11.0f), 0.0f },
                            GetRandomValue(30, 45), aleatorio(1.0f, 2.0f),
                            Fade(WHITE, 0.6f));
        }
    }

    if (j->escudo && GetRandomValue(0, 5) == 0) {
        float ang = aleatorio(0.0f, 2.0f * PI);
        float raio = raioAura(r, 8.0f);
        emitirParticula(j, PART_FAISCA,
                        (Vector2){ c.x + cosf(ang) * raio, c.y + sinf(ang) * raio },
                        (Vector2){ cosf(ang) * 0.4f - 0.5f, sinf(ang) * 0.4f - 0.2f },
                        GetRandomValue(18, 30), aleatorio(2.0f, 3.5f),
                        PALETA_OURO[GetRandomValue(0, NUM_PALETA(PALETA_OURO) - 1)]);
    }
}

static bool apertouPulo(void)
{
    return IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W) ||
           IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

static void rolarFundos(Jogo *j, float escala)
{
    for (int k = 0; k < NUM_CENARIOS; k++) {
        j->fundoX[k] -= VELOCIDADE_FUNDO * escala;
        if (j->fundoX[k] <= -j->res.larguraFundo[k]) j->fundoX[k] += j->res.larguraFundo[k];
    }
}

static void atualizarTextos(Jogo *j)
{
    for (int i = 0; i < MAX_TEXTOS; i++) {
        if (j->textos[i].vida <= 0) continue;
        j->textos[i].pos.y -= 1.2f;
        j->textos[i].vida--;
    }
}

static bool atualizarBioma(Jogo *j, float escala, float mundo)
{
    Passaro *p = &j->passaro;
    Vector2 hc; float hr;
    obterHitbox(j, &hc, &hr);
    float vel = velocidadeAtual(j->pontos) * mundo;

    if (j->cenario == CENARIO_DIA) {
        if (j->vento != 0.0f) {
            p->velocidadeY += j->vento * escala;
            if (GetRandomValue(0, 2) == 0) {
                float y = aleatorio(20.0f, ALTURA_TELA - 20.0f);
                emitirParticula(j, PART_FAISCA, (Vector2){ LARGURA_TELA + 10.0f, y },
                                (Vector2){ -10.0f, j->vento > 0 ? 2.5f : -2.5f },
                                40, 1.5f, Fade(WHITE, 0.5f));
            }
            if (--j->ventoTempo <= 0) j->vento = 0.0f;
        } else if (--j->proximoVento <= 0) {
            j->vento = GetRandomValue(0, 1) ? -0.13f : 0.13f;
            j->ventoTempo = 110;
            j->proximoVento = GetRandomValue(360, 620);
        }
    } else {
        j->vento = 0.0f;
    }

    if (j->cenario == CENARIO_NOITE && --j->proximoVagalume <= 0) {
        j->proximoVagalume = GetRandomValue(110, 200);
        for (int i = 0; i < 4; i++) {
            if (j->vagalumes[i].ativo) continue;
            j->vagalumes[i].ativo = true;
            j->vagalumes[i].pos = (Vector2){ LARGURA_TELA + 30.0f, aleatorio(120.0f, ALTURA_TELA - 120.0f) };
            j->vagalumes[i].fase = aleatorio(0.0f, 2.0f * PI);
            break;
        }
    }
    for (int i = 0; i < 4; i++) {
        if (!j->vagalumes[i].ativo) continue;
        j->vagalumes[i].fase += 0.06f * escala;
        j->vagalumes[i].pos.x -= vel * 0.8f;
        j->vagalumes[i].pos.y += sinf(j->vagalumes[i].fase) * 1.2f * escala;
        if (j->vagalumes[i].pos.x < -30.0f) { j->vagalumes[i].ativo = false; continue; }
        if (CheckCollisionCircles(hc, hr, j->vagalumes[i].pos, 16.0f)) {
            j->vagalumes[i].ativo = false;
            j->pontos++;
            j->pulsoPontos = 12;
            textoFlutuante(j, (Vector2){ j->vagalumes[i].pos.x, j->vagalumes[i].pos.y - 30.0f },
                           "+1", (Color){ 220, 255, 120, 255 }, 22);
            explosao(j, j->vagalumes[i].pos, PART_ESTRELA, 5, 0.5f, 2.0f, 5.0f, 8.0f, 20, 32,
                     PALETA_OURO, NUM_PALETA(PALETA_OURO));
        }
    }

    if (j->cenario == CENARIO_VULCAO && --j->proximoMeteoro <= 0) {
        j->proximoMeteoro = GetRandomValue(150, 260);
        for (int i = 0; i < 3; i++) {
            if (j->meteoros[i].ativo) continue;
            j->meteoros[i].ativo = true;
            j->meteoros[i].aviso = 55;
            j->meteoros[i].vy = 0.0f;
            j->meteoros[i].pos = (Vector2){ aleatorio(PASSARO_X + 60.0f, LARGURA_TELA - 60.0f), -30.0f };
            break;
        }
    }
    for (int i = 0; i < 3; i++) {
        if (!j->meteoros[i].ativo) continue;
        if (j->meteoros[i].aviso > 0) { j->meteoros[i].aviso--; continue; }
        j->meteoros[i].vy = fminf(j->meteoros[i].vy + 0.35f * escala, 9.0f);
        j->meteoros[i].pos.y += j->meteoros[i].vy * escala;
        j->meteoros[i].pos.x -= vel * 0.6f;
        if (GetRandomValue(0, 1) == 0)
            emitirParticula(j, PART_FAISCA, j->meteoros[i].pos,
                            (Vector2){ aleatorio(-1.0f, 1.0f), aleatorio(-2.5f, -1.0f) },
                            GetRandomValue(15, 25), aleatorio(2.0f, 4.0f),
                            GetRandomValue(0, 1) ? COR_LAVA : (Color){ 255, 220, 80, 255 });
        if (j->meteoros[i].pos.y > ALTURA_TELA + 30.0f) { j->meteoros[i].ativo = false; continue; }
        if (j->fantasma <= 0 && CheckCollisionCircles(hc, hr, j->meteoros[i].pos, 14.0f)) {
            j->meteoros[i].ativo = false;
            explosao(j, j->meteoros[i].pos, PART_FAISCA, 14, 2.0f, 5.0f, 2.5f, 4.0f, 18, 30,
                     PALETA_OURO, NUM_PALETA(PALETA_OURO));
            if (!absorverDano(j, hc, hr)) { finalizarPartida(j); return false; }
        }
    }
    return true;
}

static void atualizarJogando(Jogo *j)
{
    Passaro *p = &j->passaro;

    if (IsKeyPressed(KEY_ESCAPE)) { j->estado = MENU;    return; }
    if (IsKeyPressed(KEY_P))      { j->estado = PAUSADO; return; }

    atualizarTextos(j);
    if (j->avisoRecorde > 0) j->avisoRecorde--;
    if (j->pulsoPontos > 0)  j->pulsoPontos--;

    if (j->aguardando) {
        j->tempoAnim += 1.0f;
        p->velocidadeY = 0;
        p->posicao.y = ALTURA_TELA / 2.0f + sinf((float)GetTime() * 3.0f) * 10.0f;
        p->rotacao += (0.0f - p->rotacao) * SUAVIZA_ROTACAO;
        p->estado = BIRD_PARADO;
        rolarFundos(j, 1.0f);
        if (apertouPulo()) {
            j->aguardando = false;
            p->velocidadeY = FORCA_PULO;
            j->tempoAnim = 0;
        }
        atualizarParticulas(j);
        return;
    }

    if (apertouPulo()) {
        p->velocidadeY = FORCA_PULO;
        j->tempoAnim = 0;
    }

    if (j->lentidao > 0) j->lentidao--;
    const float escala = (j->lentidao > 0) ? ESCALA_LENTA : 1.0f;

    bool eraFantasma = j->fantasma > 0;
    if (j->fantasma > 0) j->fantasma--;
    const float mundo = escala * ((j->fantasma > 0) ? VELOCIDADE_FANTASMA : 1.0f);

    if (j->flashRelogio > 0) j->flashRelogio--;
    if (j->flashDourado > 0) j->flashDourado--;
    if (j->flashFantasma > 0) j->flashFantasma--;
    if (j->invulneravel > 0) j->invulneravel--;
    if (j->quebraEscudo > 0) j->quebraEscudo--;
    j->tempoAnim += escala;
    rolarFundos(j, mundo);

    for (int k = NUM_RASTRO - 1; k > 0; k--) j->rastro[k] = j->rastro[k - 1];
    j->rastro[0] = p->posicao;

    p->velocidadeY += GRAVIDADE * escala;
    if (p->velocidadeY > VEL_MAX_QUEDA) p->velocidadeY = VEL_MAX_QUEDA;
    p->posicao.y   += p->velocidadeY * escala;
    p->estado = (p->velocidadeY < 0) ? BIRD_VOANDO : BIRD_PARADO;

    float alvo = alvoRotacao(j);
    float fator = (alvo < p->rotacao) ? 0.35f : SUAVIZA_ROTACAO;
    p->rotacao += (alvo - p->rotacao) * fator * escala;

    if (eraFantasma && j->fantasma == 0) {
        Vector2 c0; float r0;
        obterHitbox(j, &c0, &r0);
        for (int i = 0; i < NUM_CANOS; i++)
            if (colideComCano(j, &j->canos[i])) j->canos[i].atravessado = true;
        explosao(j, c0, PART_QUADRADO, 10, 1.0f, 3.0f, 3.0f, 5.0f, 20, 35, PALETA_FANTASMA, NUM_PALETA(PALETA_FANTASMA));
    }

    Vector2 hc; float hr;
    obterHitbox(j, &hc, &hr);
    bool bateuTeto = (hc.y - hr <= 0);
    bool bateuChao = (hc.y + hr >= ALTURA_TELA);
    if (bateuTeto || bateuChao) {
        if (!absorverDano(j, hc, hr)) {
            finalizarPartida(j);
            return;
        }
        if (bateuTeto) {
            p->posicao.y += (hr - hc.y) + 2.0f;
            p->velocidadeY = 1.0f;
        } else {
            p->posicao.y -= (hc.y + hr - ALTURA_TELA) + 2.0f;
            p->velocidadeY = FORCA_PULO;
            j->tempoAnim = 0;
        }
        obterHitbox(j, &hc, &hr);
    }

    if (!atualizarBioma(j, escala, mundo)) return;

    const float velocidade = velocidadeAtual(j->pontos) * mundo;

    for (int i = 0; i < NUM_CANOS; i++) {
        Cano *c = &j->canos[i];
        c->x -= velocidade;

        if (c->amplitude > 0.0f) {
            c->fase += 0.035f * escala;
            c->aberturaY = c->baseY + sinf(c->fase) * c->amplitude;
        }
        c->macaY = c->aberturaY + c->itemOffset;

        if (c->x < -(LARGURA_CANO + maiorOffset(&j->res.canos[c->visual]))) {
            c->x += NUM_CANOS * DISTANCIA_CANOS;
            sortearCano(j, c);
        }

        if (!c->atravessado && j->fantasma <= 0 && colideComCano(j, c)) {
            if (!absorverDano(j, hc, hr)) {
                finalizarPartida(j);
                return;
            }
            c->atravessado = true;
        }

        if (!c->passou && p->posicao.x > c->x + LARGURA_CANO) {
            c->passou = true;
            j->pontos++;
            j->pulsoPontos = 12;

            Vector2 posTexto = { p->posicao.x, p->posicao.y - 40.0f };
            if (fabsf(hc.y - c->aberturaY) <= MARGEM_PERFEITO) {
                j->combo++;
                if (j->combo > j->melhorCombo) j->melhorCombo = j->combo;
                int bonus = (j->combo >= 5) ? 2 : 1;
                j->pontos += bonus;
                textoFlutuante(j, posTexto,
                               j->combo >= 2 ? TextFormat("COMBO x%d  +%d", j->combo, bonus + 1)
                                             : TextFormat("PERFEITO +%d", bonus + 1),
                               COR_OURO_CLARO, 22);
                explosao(j, hc, PART_ESTRELA, 3, 0.5f, 1.5f, 5.0f, 8.0f, 18, 28, PALETA_OURO, NUM_PALETA(PALETA_OURO));
            } else {
                j->combo = 0;
                textoFlutuante(j, posTexto, "+1", WHITE, 22);
            }

            if (!j->novoRecorde && j->recordeInicial > 0 && j->pontos > j->recordeInicial) {
                j->novoRecorde = true;
                j->avisoRecorde = DURACAO_AVISO_RECORDE;
                explosao(j, hc, PART_FAISCA, 20, 2.0f, 6.0f, 3.0f, 5.0f, 30, 50, PALETA_OURO, NUM_PALETA(PALETA_OURO));
            }

            int novoCenario = cenarioPorPontos(j->pontos);
            if (novoCenario != j->cenario) trocarCenario(j, novoCenario);
        }

        if (c->temItem) {
            Vector2 centroItem = { c->x + LARGURA_CANO / 2.0f, c->macaY };
            float raioItem = (c->item == ITEM_DOURADA) ? MACA_RAIO
                           : (c->item == ITEM_FANTASMA ? FANTASMA_RAIO : RELOGIO_RAIO);
            if (CheckCollisionCircles(hc, hr, centroItem, raioItem)) {
                c->temItem = false;
                if (c->item == ITEM_DOURADA) {
                    j->escudo = true;
                    j->flashDourado = DURACAO_FLASH;
                    efeitoColetarDourada(j, centroItem);
                } else if (c->item == ITEM_FANTASMA) {
                    j->fantasma = DURACAO_FANTASMA;
                    j->flashFantasma = DURACAO_FLASH;
                    for (int k = 0; k < NUM_RASTRO; k++) j->rastro[k] = p->posicao;
                    efeitoColetarFantasma(j, centroItem);
                } else {
                    j->lentidao = DURACAO_LENTIDAO;
                    j->flashRelogio = DURACAO_FLASH / 2;
                    efeitoColetarRelogio(j, centroItem);
                }
            }
        }
    }

    atualizarParticulas(j);
}

static void atualizar(Jogo *j)
{
    if (IsKeyPressed(KEY_H)) j->mostrarHitbox = !j->mostrarHitbox;

    if (j->estado != PAUSADO) {
        j->tremor *= 0.88f;
        if (j->tremor < 0.3f) j->tremor = 0.0f;
        if (j->transicao > 0)    j->transicao--;
        if (j->avisoCenario > 0) j->avisoCenario--;
    }

    switch (j->estado)
    {
        case MENU:
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) iniciarPartida(j);
            break;

        case JOGANDO:
            atualizarJogando(j);
            break;

        case PAUSADO:
            if (IsKeyPressed(KEY_P))      j->estado = JOGANDO;
            if (IsKeyPressed(KEY_ESCAPE)) j->estado = MENU;
            break;

        case GAMEOVER:
            atualizarParticulas(j);
            if (IsKeyPressed(KEY_ENTER))  iniciarPartida(j);
            else if (IsKeyPressed(KEY_ESCAPE)) j->estado = MENU;
            break;
    }
}

static void desenharTextoContorno(const char *texto, int x, int y, int tamanho, Color cor, Color contorno)
{
    int e = (tamanho >= 40) ? 3 : (tamanho >= 24 ? 2 : 1);
    contorno.a = cor.a;
    for (int dx = -e; dx <= e; dx += e) {
        for (int dy = -e; dy <= e; dy += e) {
            if (dx != 0 || dy != 0) DrawText(texto, x + dx, y + dy, tamanho, contorno);
        }
    }
    DrawText(texto, x, y, tamanho, cor);
}

static void desenharTextoCentradoEm(const char *texto, int centroX, int y, int tamanho,
                                    Color cor, Color contorno)
{
    desenharTextoContorno(texto, centroX - MeasureText(texto, tamanho) / 2, y, tamanho, cor, contorno);
}

static void desenharTextoCentralizado(const char *texto, int y, int tamanho, Color cor, Color contorno)
{
    desenharTextoCentradoEm(texto, LARGURA_TELA / 2, y, tamanho, cor, contorno);
}

static void desenharEstrela(Vector2 c, float raio, float rotGraus, Color cor)
{
    float espessura = (raio > 6.0f) ? 3.0f : 2.0f;
    for (int k = 0; k < 2; k++) {
        float a = (rotGraus + k * 90.0f) * DEG2RAD;
        Vector2 d = { cosf(a) * raio, sinf(a) * raio };
        DrawLineEx((Vector2){c.x - d.x, c.y - d.y}, (Vector2){c.x + d.x, c.y + d.y}, espessura, cor);
    }
    DrawCircleV(c, raio * 0.35f, (Color){255, 255, 255, cor.a});
}

static void desenharVinheta(Color cor, float alfa, int espessura)
{
    Color forte = Fade(cor, alfa), fraco = Fade(cor, 0.0f);
    DrawRectangleGradientV(0, 0, LARGURA_TELA, espessura, forte, fraco);
    DrawRectangleGradientV(0, ALTURA_TELA - espessura, LARGURA_TELA, espessura, fraco, forte);
    DrawRectangleGradientH(0, 0, espessura, ALTURA_TELA, forte, fraco);
    DrawRectangleGradientH(LARGURA_TELA - espessura, 0, espessura, ALTURA_TELA, fraco, forte);
}

static void desenharHistorico(Node *lista, Rectangle painel)
{
    if (lista == NULL) return;

    int recorde;
    int total = estatisticas(lista, &recorde);
    int x = (int)painel.x + 16;
    int y = (int)painel.y + 14;

    DrawRectangleRec(painel, Fade((Color){10, 14, 30, 255}, 0.78f));
    DrawRectangleLinesEx(painel, 2, Fade(COR_OURO, 0.9f));
    DrawText("RANKING DE PONTOS", x, y, 22, COR_OURO_CLARO);
    DrawRectangle(x, y + 28, (int)painel.width - 32, 2, Fade(COR_OURO, 0.6f));

    if (total == 0) {
        DrawText("Nenhuma partida registrada.", x, y + 42, 18, (Color){200, 210, 225, 255});
        return;
    }

    DrawText(TextFormat("Recorde: %d", recorde), x, y + 38, 20, COR_OURO);

    int indice = 0;
    y += 70;

    for (Node *n = lista->next; n != NULL && indice < MAX_HISTORICO; n = n->next, indice++) {
        Color cor = (Color){225, 230, 240, 255};
        if (indice == 0) cor = COR_OURO;
        else if (indice == 1) cor = COR_PRATA;
        else if (indice == 2) cor = COR_BRONZE;

        DrawText(TextFormat("%d. %d pontos", indice + 1, n->data), x, y, 18, cor);
        y += 24;
    }
}

static void desenharGameOver(const Jogo *j)
{
    const int centroEsquerda = 240;
    const Rectangle painelHistorico = {480, 150, 300, 300};

    DrawRectangle(0, 0, LARGURA_TELA, ALTURA_TELA, Fade(BLACK, 0.5f));

    desenharTextoCentradoEm("GAME OVER", centroEsquerda, 130, 50,
                            (Color){255, 80, 80, 255}, (Color){70, 0, 0, 255});
    desenharTextoCentradoEm(TextFormat("PONTOS: %d", j->pontos), centroEsquerda, 200, 30,
                            WHITE, COR_CONTORNO);

    const char *medalha = NULL; Color corMedalha = WHITE;
    if (j->pontos >= 100)     { medalha = "PLATINA"; corMedalha = (Color){200, 240, 255, 255}; }
    else if (j->pontos >= 50) { medalha = "OURO";    corMedalha = COR_OURO; }
    else if (j->pontos >= 25) { medalha = "PRATA";   corMedalha = COR_PRATA; }
    else if (j->pontos >= 10) { medalha = "BRONZE";  corMedalha = COR_BRONZE; }
    if (medalha != NULL) {
        const char *txt = TextFormat("MEDALHA DE %s", medalha);
        int l = MeasureText(txt, 20) + 34;
        int x = centroEsquerda - l / 2;
        DrawCircle(x + 13, 257, 14, corMedalha);
        DrawCircleLines(x + 13, 257, 14, COR_CONTORNO);
        DrawCircle(x + 9, 253, 4, Fade(WHITE, 0.7f));
        desenharTextoContorno(txt, x + 34, 247, 20, corMedalha, COR_CONTORNO);
    }
    desenharTextoCentradoEm(TextFormat("MELHOR COMBO: x%d", j->melhorCombo), centroEsquerda, 284, 18,
                            COR_OURO_CLARO, COR_CONTORNO);
    if (j->novoRecorde) {
        float pisca = 0.6f + 0.4f * sinf((float)GetTime() * 6.0f);
        desenharTextoCentradoEm("NOVO RECORDE", centroEsquerda, 310, 24, Fade(COR_OURO, pisca), COR_OURO_ESC);
    }

    desenharTextoCentradoEm("ENTER - REINICIAR", centroEsquerda, 355, 25,
                            (Color){140, 245, 160, 255}, (Color){10, 60, 20, 255});
    desenharTextoCentradoEm("ESC - MENU", centroEsquerda, 395, 25,
                            (Color){170, 205, 255, 255}, (Color){10, 30, 70, 255});

    desenharHistorico(j->lista, painelHistorico);
}

static void desenharCorpoLadrilhado(Texture2D tex, Rectangle src, float x, float yInicio, bool paraCima)
{
    /* Tudo alinhado a pixels inteiros: posicoes fracionarias com filtro
       POINT faziam os ladrilhos tremerem e abrirem frestas de 1px. */
    const float escala = LARGURA_CANO / src.width;
    const float alturaLadrilho = roundf(src.height * escala);
    const float px = roundf(x);
    float y = roundf(yInicio);

    if (alturaLadrilho < 1.0f) return;

    if (paraCima) {
        /* Ladrilha de baixo (encostado na ponta) para cima; o ladrilho
           cortado fica no topo da tela, fora da vista do jogador. */
        while (y > 0) {
            float topo = y - alturaLadrilho;
            float cortado = (topo < 0) ? -topo : 0;
            Rectangle origem  = {src.x, src.y + cortado / escala,
                                 src.width, (alturaLadrilho - cortado) / escala};
            Rectangle destino = {px, topo + cortado, LARGURA_CANO, alturaLadrilho - cortado};
            DrawTexturePro(tex, origem, destino, (Vector2){0, 0}, 0.0f, WHITE);
            y = topo;
        }
    } else {
        while (y < ALTURA_TELA) {
            float restante = ALTURA_TELA - y;
            float altura = (restante < alturaLadrilho) ? restante : alturaLadrilho;
            Rectangle origem  = {src.x, src.y, src.width, altura / escala};
            Rectangle destino = {px, y, LARGURA_CANO, altura};
            DrawTexturePro(tex, origem, destino, (Vector2){0, 0}, 0.0f, WHITE);
            y += alturaLadrilho;
        }
    }
}

static void desenharUmFundo(const Jogo *j, int cenario, float alfa)
{
    const Recursos *r = &j->res;
    Texture2D tex = r->fundos[cenario];
    float largura = r->larguraFundo[cenario];
    Rectangle origem = {0, 0, (float)tex.width, (float)tex.height};

    for (float x = j->fundoX[cenario]; x < LARGURA_TELA; x += largura) {
        Rectangle destino = { x, 0, largura + 1, ALTURA_TELA };
        DrawTexturePro(tex, origem, destino, (Vector2){0, 0}, 0.0f, Fade(WHITE, alfa));
    }
}

static void desenharFundo(const Jogo *j)
{
    if (j->transicao > 0) {
        float t = 1.0f - (float)j->transicao / DURACAO_TRANSICAO;
        float suave = t * t * (3.0f - 2.0f * t);
        desenharUmFundo(j, j->cenarioAnterior, 1.0f);
        desenharUmFundo(j, j->cenario, suave);
    } else {
        desenharUmFundo(j, j->cenario, 1.0f);
    }
}

static void desenharAvisoCenario(const Jogo *j)
{
    if (j->avisoCenario <= 0 || j->cenario == CENARIO_DIA) return;

    float t = (float)j->avisoCenario / DURACAO_AVISO_CENARIO;
    float alfa = (t > 0.85f) ? (1.0f - t) / 0.15f : (t < 0.3f ? t / 0.3f : 1.0f);
    float subida = (1.0f - t) * 20.0f;

    const bool vulcao = (j->cenario == CENARIO_VULCAO);
    const char *titulo = vulcao ? "VULCAO" : "NOITE";
    Color cor      = vulcao ? COR_LAVA     : COR_NOITE;
    Color contorno = vulcao ? COR_LAVA_ESC : COR_NOITE_ESC;

    desenharVinheta(vulcao ? (Color){255, 60, 0, 255} : (Color){0, 10, 50, 255}, 0.55f * t, 110);
    desenharTextoCentralizado(titulo, 150 - (int)subida, 40, Fade(cor, alfa), contorno);
}

static void desenharItem(const Jogo *j, const Cano *c, int i)
{
    const Recursos *r = &j->res;
    float t = (float)GetTime();
    Vector2 centro = { c->x + LARGURA_CANO / 2.0f, c->macaY + sinf(t * 4.0f + i) * 4.0f };

    if (c->item == ITEM_FANTASMA) {
        float pulso = 0.5f + 0.5f * sinf(t * 3.0f + i);
        centro.y += sinf(t * 2.0f + i) * 5.0f;
        for (int k = 3; k >= 1; k--)
            DrawCircleV(centro, 22.0f + k * 7.0f + 3.0f * pulso, Fade(COR_FANTASMA, 0.08f * (4 - k)));
        DrawTexturePro(r->fantasma, r->origemFantasma,
                       (Rectangle){centro.x, centro.y, FANTASMA_LARGURA, FANTASMA_ALTURA},
                       (Vector2){FANTASMA_LARGURA / 2.0f, FANTASMA_ALTURA / 2.0f},
                       sinf(t * 2.5f + i) * 8.0f, Fade(WHITE, 0.75f + 0.25f * pulso));
        for (int k = 0; k < 3; k++) {
            float ang = -t * 1.8f + i + k * (2.0f * PI / 3.0f);
            Vector2 pos = { centro.x + cosf(ang) * 30.0f, centro.y + sinf(ang) * 30.0f };
            DrawCircleV(pos, 3.0f, Fade(COR_FANTASMA, 0.8f));
        }
    } else if (c->item == ITEM_DOURADA) {
        float pulso = 0.5f + 0.5f * sinf(t * 5.0f + i);
        for (int k = 3; k >= 1; k--)
            DrawCircleV(centro, 24.0f + k * 7.0f + 3.0f * pulso, Fade(COR_OURO, 0.07f * (4 - k)));

        DrawTexturePro(r->dourada,
                       (Rectangle){0, 0, (float)r->dourada.width, (float)r->dourada.height},
                       (Rectangle){centro.x, centro.y, MACA_LARGURA, MACA_ALTURA},
                       (Vector2){MACA_LARGURA / 2.0f, MACA_ALTURA / 2.0f}, 0.0f, WHITE);

        for (int k = 0; k < 3; k++) {
            float ang = t * 2.2f + i + k * (2.0f * PI / 3.0f);
            Vector2 pos = { centro.x + cosf(ang) * MACA_LARGURA * 0.66f,
                            centro.y + sinf(ang) * MACA_ALTURA * 0.66f };
            desenharEstrela(pos, 4.0f + 2.0f * sinf(t * 7.0f + k * 2.0f), t * 100.0f, COR_OURO_CLARO);
        }
    } else {
        float pulso = 0.5f + 0.5f * sinf(t * 4.0f + i);
        for (int k = 2; k >= 1; k--)
            DrawCircleV(centro, 22.0f + k * 7.0f + 2.0f * pulso, Fade(COR_CIANO, 0.08f * (3 - k)));

        DrawTexturePro(r->relogio,
                       (Rectangle){0, 0, (float)r->relogio.width, (float)r->relogio.height},
                       (Rectangle){centro.x, centro.y, RELOGIO_TAM, RELOGIO_TAM},
                       (Vector2){RELOGIO_TAM / 2.0f, RELOGIO_TAM / 2.0f}, 0.0f, WHITE);

        for (int k = 0; k < 4; k++) {
            float ang = t * 3.0f + i - k * 0.22f;
            Vector2 pos = { centro.x + cosf(ang) * RELOGIO_TAM * 0.68f,
                            centro.y + sinf(ang) * RELOGIO_TAM * 0.68f };
            DrawCircleV(pos, 3.5f - k * 0.7f, Fade(k == 0 ? WHITE : COR_CIANO, 1.0f - k * 0.22f));
        }
    }
}

static void desenharCanos(const Jogo *j)
{
    for (int i = 0; i < NUM_CANOS; i++) {
        const Cano *c = &j->canos[i];
        const VisualCano *v = &j->res.canos[c->visual];
        const float x          = roundf(c->x);
        const float alturaCima = roundf(c->aberturaY - c->espaco / 2.0f);
        const float yBaixo     = roundf(c->aberturaY + c->espaco / 2.0f);
        const float topoPonta  = alturaCima - v->cima.altura;
        const float fimPonta   = yBaixo + v->baixo.altura;

        /* O corpo avanca 1px por baixo da ponta para nunca sobrar fresta;
           a ponta e desenhada depois e cobre essa sobreposicao. */
        desenharCorpoLadrilhado(v->corpo, v->origemCorpo, x, topoPonta + 1.0f, true);
        DrawTexturePro(v->cima.tex, v->cima.origem,
                       (Rectangle){x - v->cima.offset, topoPonta, v->cima.largura, v->cima.altura},
                       (Vector2){0, 0}, 0.0f, WHITE);

        desenharCorpoLadrilhado(v->corpo, v->origemCorpo, x, fimPonta - 1.0f, false);
        DrawTexturePro(v->baixo.tex, v->baixo.origem,
                       (Rectangle){x - v->baixo.offset, yBaixo, v->baixo.largura, v->baixo.altura},
                       (Vector2){0, 0}, 0.0f, WHITE);

        if (c->temItem) desenharItem(j, c, i);
    }
}

static void desenharPassaro(const Jogo *j)
{
    const Passaro *p = &j->passaro;
    const Recursos *r = &j->res;

    int frame = escolherFrame(j);
    Texture2D sprite = r->passaro[frame];

    float rotacao = calcularRotacao(j);

    float w = sprite.width  * ESCALA_PASSARO;
    float h = sprite.height * ESCALA_PASSARO;

    Color tint = WHITE;
    if (j->lentidao > 0 && j->estado != GAMEOVER) {
        float t = 0.5f + 0.5f * sinf((float)GetTime() * 6.0f);
        tint = (Color){ (unsigned char)(255 - 110 * t),
                        (unsigned char)(255 - 25 * t), 255, 255 };
    }

    if (j->fantasma > 0 && j->estado != GAMEOVER) {
        float t = 0.5f + 0.5f * sinf((float)GetTime() * 8.0f);
        tint = (Color){ (unsigned char)(200 + 40 * t), (unsigned char)(185 + 40 * t), 255,
                        (unsigned char)(150 + 60 * t) };
        if (j->fantasma < 70 && (j->fantasma / 5) % 2 == 0) tint.a = 255;

        for (int k = NUM_RASTRO - 1; k >= 1; k--) {
            float a = 0.28f * (1.0f - (float)k / NUM_RASTRO);
            Vector2 pos = { j->rastro[k].x - k * 9.0f, j->rastro[k].y };
            DrawTexturePro(sprite, (Rectangle){0, 0, -(float)sprite.width, (float)sprite.height},
                           (Rectangle){pos.x, pos.y, w, h}, (Vector2){w / 2.0f, h / 2.0f},
                           rotacao, Fade(COR_FANTASMA, a));
        }
    }

    if (j->invulneravel > 0 && j->estado != GAMEOVER && (j->invulneravel / 3) % 2 == 0)
        tint.a = 100;

    DrawTexturePro(sprite,
                   (Rectangle){0, 0, -(float)sprite.width, (float)sprite.height},
                   (Rectangle){p->posicao.x, p->posicao.y, w, h},
                   (Vector2){w / 2.0f, h / 2.0f},
                   rotacao, tint);

    if (j->mostrarHitbox) {
        Vector2 c; float raio;
        obterHitbox(j, &c, &raio);
        DrawCircleLinesV(c, raio, RED);
        DrawCircleV(c, 2, RED);
    }
}

static void desenharAuraRelogio(const Jogo *j)
{
    if (j->lentidao <= 0) return;

    Vector2 c; float r;
    obterHitbox(j, &c, &r);

    float raio = raioAura(r, 14.0f);
    float t = (float)GetTime();
    float intensidade = (j->lentidao < 60) ? j->lentidao / 60.0f : 1.0f;

    DrawCircleV(c, raio, Fade(COR_CIANO, 0.10f * intensidade));
    DrawRing(c, raio - 2.0f, raio, 0, 360, 48, Fade(COR_CIANO, 0.7f * intensidade));

    for (int k = 0; k < 12; k++) {
        float a = k * 30.0f * DEG2RAD;
        float tam = (k % 3 == 0) ? 8.0f : 4.0f;
        Vector2 fora = { c.x + cosf(a) * (raio - 2.0f),       c.y + sinf(a) * (raio - 2.0f) };
        Vector2 dentro = { c.x + cosf(a) * (raio - 2.0f - tam), c.y + sinf(a) * (raio - 2.0f - tam) };
        DrawLineEx(dentro, fora, 2.0f, Fade(WHITE, 0.85f * intensidade));
    }

    float aSeg = t * 3.0f - PI / 2.0f;
    float aMin = -t * 0.5f - PI / 2.0f;
    DrawLineEx((Vector2){c.x + cosf(aSeg) * raio * 0.55f, c.y + sinf(aSeg) * raio * 0.55f},
               (Vector2){c.x + cosf(aSeg) * (raio - 5.0f), c.y + sinf(aSeg) * (raio - 5.0f)},
               2.0f, Fade(COR_CIANO, 0.9f * intensidade));
    DrawLineEx((Vector2){c.x + cosf(aMin) * raio * 0.55f, c.y + sinf(aMin) * raio * 0.55f},
               (Vector2){c.x + cosf(aMin) * (raio * 0.85f), c.y + sinf(aMin) * (raio * 0.85f)},
               3.0f, Fade(WHITE, 0.75f * intensidade));
}

static void desenharAuraFantasma(const Jogo *j)
{
    if (j->fantasma <= 0) return;

    Vector2 c; float r;
    obterHitbox(j, &c, &r);
    float t = (float)GetTime();
    float intensidade = (j->fantasma < 60) ? j->fantasma / 60.0f : 1.0f;

    DrawCircleV(c, raioAura(r, 12.0f), Fade(COR_FANTASMA, 0.12f * intensidade));
    Vector2 pos = { c.x - r * 1.6f, c.y - r * 1.4f + sinf(t * 4.0f) * 5.0f };
    const Recursos *res = &j->res;
    DrawTexturePro(res->fantasma, res->origemFantasma,
                   (Rectangle){pos.x, pos.y, FANTASMA_LARGURA * 0.7f, FANTASMA_ALTURA * 0.7f},
                   (Vector2){FANTASMA_LARGURA * 0.35f, FANTASMA_ALTURA * 0.35f},
                   sinf(t * 3.0f) * 10.0f, Fade(WHITE, 0.8f * intensidade));
}

static void desenharEscudo(const Jogo *j)
{
    if (!j->escudo) return;

    Vector2 c; float r;
    obterHitbox(j, &c, &r);

    float raio = raioAura(r, 8.0f);
    float t = (float)GetTime();
    float pulso = 0.5f + 0.5f * sinf(t * 4.0f);

    DrawCircleV(c, raio + 6.0f + 3.0f * pulso, Fade(COR_OURO, 0.10f));
    DrawCircleV(c, raio, Fade(COR_OURO, 0.16f + 0.08f * pulso));
    DrawRing(c, raio - 3.0f, raio, 0, 360, 48, Fade(COR_OURO, 0.75f + 0.25f * pulso));
    DrawRing(c, raio, raio + 2.0f, 0, 360, 48, Fade(WHITE, 0.25f));

    float a = t * 120.0f;
    DrawRing(c, raio - 3.0f, raio, a, a + 50.0f, 12, Fade(WHITE, 0.9f));
    DrawRing(c, raio - 3.0f, raio, a + 180.0f, a + 205.0f, 8, Fade(WHITE, 0.6f));

    for (int k = 0; k < 3; k++) {
        float ang = t * 2.0f + k * (2.0f * PI / 3.0f);
        Vector2 pos = { c.x + cosf(ang) * (raio + 2.0f), c.y + sinf(ang) * (raio + 2.0f) };
        desenharEstrela(pos, 4.0f + 2.0f * sinf(t * 6.0f + k), t * 90.0f, COR_OURO_CLARO);
    }
}

static void desenharParticulas(const Jogo *j)
{
    for (int i = 0; i < MAX_PARTICULAS; i++) {
        const Particula *q = &j->particulas[i];
        if (q->vida <= 0) continue;

        float v = (float)q->vida / (float)q->vidaMax;

        switch (q->tipo)
        {
            case PART_FAISCA: {
                Vector2 cauda = { q->pos.x - q->vel.x * 4.0f, q->pos.y - q->vel.y * 4.0f };
                DrawLineEx(cauda, q->pos, q->tamanho * v + 1.0f, Fade(q->cor, v * 0.7f));
                DrawCircleV(q->pos, q->tamanho * (0.4f + 0.6f * v), Fade(q->cor, v));
            } break;

            case PART_QUADRADO:
            case PART_ESTILHACO: {
                float s = q->tamanho * (0.5f + 0.5f * v);
                DrawRectanglePro((Rectangle){q->pos.x, q->pos.y, s, s},
                                 (Vector2){s / 2.0f, s / 2.0f}, q->rotacao, Fade(q->cor, v));
            } break;

            case PART_ESTRELA: {
                float brilho = (v > 0.3f) ? 1.0f : v / 0.3f;
                desenharEstrela(q->pos, q->tamanho * (0.3f + 0.7f * sinf(v * PI)),
                                q->rotacao, Fade(q->cor, brilho));
            } break;

            case PART_ANEL: {
                float p = 1.0f - v;
                float suave = 1.0f - (1.0f - p) * (1.0f - p);
                float raio = q->tamanho * suave;
                float espessura = 1.0f + 5.0f * v;
                DrawRing(q->pos, fmaxf(raio - espessura, 0.0f), raio, 0, 360, 48, Fade(q->cor, v));
            } break;
        }
    }
}

static void desenharEfeitoRelogio(const Jogo *j)
{
    if (j->flashRelogio > 0) {
        float t = (float)j->flashRelogio / (DURACAO_FLASH / 2.0f);
        DrawRectangle(0, 0, LARGURA_TELA, ALTURA_TELA, Fade(COR_CIANO, 0.28f * t));
    }

    if (j->lentidao <= 0) return;

    float intensidade = (j->lentidao < 60) ? j->lentidao / 60.0f : 1.0f;
    float pulso = 0.5f + 0.5f * sinf((float)GetTime() * 5.0f);

    DrawRectangle(0, 0, LARGURA_TELA, ALTURA_TELA, Fade(COR_AZUL, (0.05f + 0.05f * pulso) * intensidade));
    desenharVinheta(COR_AZUL, (0.40f + 0.20f * pulso) * intensidade, 80);

    const float barraL = 220.0f, barraA = 12.0f, barraY = 54.0f;
    float barraX = (LARGURA_TELA - barraL) / 2.0f;
    const char *texto = "TEMPO LENTO";
    int larguraTexto = MeasureText(texto, 24);
    float icone = 36.0f;
    float inicioX = (LARGURA_TELA - (larguraTexto + 10 + icone)) / 2.0f;

    DrawTexturePro(j->res.relogio,
                   (Rectangle){0, 0, (float)j->res.relogio.width, (float)j->res.relogio.height},
                   (Rectangle){inicioX, 10, icone, icone}, (Vector2){0, 0}, 0.0f, WHITE);

    float alfaTexto = (j->lentidao < 60) ? 0.55f + 0.45f * pulso : 1.0f;
    desenharTextoContorno(texto, (int)(inicioX + icone + 10), 16, 24,
                          Fade(COR_CIANO, alfaTexto), COR_CIANO_ESC);

    float preenchido = barraL * j->lentidao / DURACAO_LENTIDAO;
    DrawRectangle((int)barraX, (int)barraY, (int)barraL, (int)barraA, Fade(BLACK, 0.55f));
    DrawRectangleGradientH((int)barraX, (int)barraY, (int)preenchido, (int)barraA,
                           (Color){60, 140, 255, 255}, COR_CIANO);
    DrawRectangle((int)barraX, (int)barraY, (int)preenchido, 3, Fade(WHITE, 0.35f));
    DrawRectangleLines((int)barraX, (int)barraY, (int)barraL, (int)barraA, WHITE);
}

static void desenharEfeitoFantasma(const Jogo *j)
{
    if (j->flashFantasma > 0) {
        float t = (float)j->flashFantasma / DURACAO_FLASH;
        float alfa = (t > 0.35f) ? 1.0f : t / 0.35f;
        DrawRectangle(0, 0, LARGURA_TELA, ALTURA_TELA, Fade(COR_FANTASMA, 0.25f * t));
        desenharTextoCentralizado("FANTASMA", 110 - (int)((1.0f - t) * 30.0f), 36,
                                  Fade(COR_FANTASMA, alfa), COR_FANTASMA_ESC);
    }
    if (j->fantasma <= 0) return;

    float intensidade = (j->fantasma < 60) ? j->fantasma / 60.0f : 1.0f;
    float pulso = 0.5f + 0.5f * sinf((float)GetTime() * 5.0f);
    desenharVinheta(COR_FANTASMA_ESC, (0.35f + 0.15f * pulso) * intensidade, 90);

    const float baseY = (j->lentidao > 0) ? 74.0f : 10.0f;
    const float barraL = 220.0f, barraA = 12.0f, barraY = baseY + 44.0f;
    float barraX = (LARGURA_TELA - barraL) / 2.0f;
    const char *texto = "MODO FANTASMA";
    int larguraTexto = MeasureText(texto, 24);
    float iconeL = 26.0f, iconeA = 36.0f;
    float inicioX = (LARGURA_TELA - (larguraTexto + 10 + iconeL)) / 2.0f;

    DrawTexturePro(j->res.fantasma, j->res.origemFantasma,
                   (Rectangle){inicioX, baseY, iconeL, iconeA}, (Vector2){0, 0}, 0.0f, WHITE);
    float alfaTexto = (j->fantasma < 70) ? 0.55f + 0.45f * pulso : 1.0f;
    desenharTextoContorno(texto, (int)(inicioX + iconeL + 10), (int)baseY + 6, 24,
                          Fade(COR_FANTASMA, alfaTexto), COR_FANTASMA_ESC);

    float preenchido = barraL * j->fantasma / DURACAO_FANTASMA;
    DrawRectangle((int)barraX, (int)barraY, (int)barraL, (int)barraA, Fade(BLACK, 0.55f));
    DrawRectangleGradientH((int)barraX, (int)barraY, (int)preenchido, (int)barraA,
                           (Color){140, 100, 240, 255}, COR_FANTASMA);
    DrawRectangle((int)barraX, (int)barraY, (int)preenchido, 3, Fade(WHITE, 0.35f));
    DrawRectangleLines((int)barraX, (int)barraY, (int)barraL, (int)barraA, WHITE);
}

static float intensidadeCenario(const Jogo *j, int cenario)
{
    float t = (j->transicao > 0) ? 1.0f - (float)j->transicao / DURACAO_TRANSICAO : 1.0f;
    if (j->cenario == cenario) return t;
    if (j->cenarioAnterior == cenario && j->transicao > 0) return 1.0f - t;
    return 0.0f;
}

static void desenharMeteoros(const Jogo *j)
{
    float t = (float)GetTime();
    for (int i = 0; i < 3; i++) {
        if (!j->meteoros[i].ativo) continue;
        Vector2 m = j->meteoros[i].pos;
        if (j->meteoros[i].aviso > 0) {
            if ((j->meteoros[i].aviso / 6) % 2 == 0) {
                DrawTriangle((Vector2){ m.x, 46 }, (Vector2){ m.x + 12, 24 }, (Vector2){ m.x - 12, 24 }, COR_LAVA);
                DrawText("!", (int)m.x - 3, 26, 18, COR_LAVA_ESC);
            }
            continue;
        }
        DrawCircleV(m, 24.0f + 3.0f * sinf(t * 12.0f + i), Fade(COR_LAVA, 0.25f));
        DrawCircleV(m, 15.0f, COR_LAVA);
        DrawCircleV(m, 9.0f, (Color){ 255, 220, 90, 255 });
    }
}

static void desenharNoite(const Jogo *j)
{
    float k = intensidadeCenario(j, CENARIO_NOITE);
    if (k > 0.0f && j->estado != MENU) {
        Vector2 c; float r;
        obterHitbox(j, &c, &r);
        for (int i = 0; i < 6; i++)
            DrawRing(c, 130.0f + i * 22.0f, 1400.0f, 0, 360, 64, Fade((Color){ 0, 4, 20, 255 }, 0.1f * k));
    }
    float t = (float)GetTime();
    for (int i = 0; i < 4; i++) {
        if (!j->vagalumes[i].ativo) continue;
        Vector2 v = j->vagalumes[i].pos;
        float pulso = 0.5f + 0.5f * sinf(t * 6.0f + i);
        DrawCircleV(v, 18.0f + 4.0f * pulso, Fade((Color){ 200, 255, 100, 255 }, 0.15f));
        DrawCircleV(v, 9.0f, Fade((Color){ 220, 255, 120, 255 }, 0.5f + 0.3f * pulso));
        DrawCircleV(v, 4.0f, WHITE);
    }
}

static void desenharTextosJogo(const Jogo *j)
{
    for (int i = 0; i < MAX_TEXTOS; i++) {
        if (j->textos[i].vida <= 0) continue;
        float v = j->textos[i].vida / 50.0f;
        float alfa = (v > 0.4f) ? 1.0f : v / 0.4f;
        desenharTextoCentradoEm(j->textos[i].txt, (int)j->textos[i].pos.x, (int)j->textos[i].pos.y,
                                j->textos[i].tam, Fade(j->textos[i].cor, alfa), COR_CONTORNO);
    }

    if (j->avisoRecorde > 0) {
        float t = (float)j->avisoRecorde / DURACAO_AVISO_RECORDE;
        float alfa = (t > 0.3f) ? 1.0f : t / 0.3f;
        float escala = 1.0f + 0.08f * sinf((float)GetTime() * 10.0f);
        desenharTextoCentralizado("NOVO RECORDE", 220, (int)(40 * escala), Fade(COR_OURO, alfa), COR_OURO_ESC);
    }

    if (j->aguardando && j->estado == JOGANDO) {
        float pisca = 0.6f + 0.4f * sinf((float)GetTime() * 5.0f);
        desenharTextoCentralizado("PRONTO?", 170, 48, Fade(WHITE, pisca), COR_CONTORNO);
    }

    if (j->combo >= 2 && j->estado != GAMEOVER) {
        const char *txt = TextFormat("COMBO x%d", j->combo);
        desenharTextoContorno(txt, LARGURA_TELA - MeasureText(txt, 26) - 20, 20, 26, COR_OURO_CLARO, COR_OURO_ESC);
    }
}

static void desenharFlashDourado(const Jogo *j)
{
    if (j->flashDourado > 0) {
        float t = (float)j->flashDourado / DURACAO_FLASH;
        float alfa = (t > 0.35f) ? 1.0f : t / 0.35f;
        float subida = (1.0f - t) * 30.0f;

        DrawRectangle(0, 0, LARGURA_TELA, ALTURA_TELA, Fade(COR_OURO_CLARO, 0.28f * t));
        desenharVinheta(COR_OURO, 0.75f * t, 110);

        desenharTextoCentralizado("ESCUDO", 110 - (int)subida, 36,
                                  Fade(COR_OURO, alfa), COR_OURO_ESC);
    }

    if (j->quebraEscudo > 0) {
        float t = (float)j->quebraEscudo / DURACAO_AVISO_QUEBRA;
        float alfa = (t > 0.35f) ? 1.0f : t / 0.35f;

        DrawRectangle(0, 0, LARGURA_TELA, ALTURA_TELA, Fade(WHITE, 0.30f * t * t * t));
        desenharTextoCentralizado("ESCUDO QUEBROU", 110, 28,
                                  Fade((Color){255, 150, 40, 255}, alfa), (Color){90, 30, 0, 255});
    }
}

static void desenharHudEscudo(const Jogo *j)
{
    if (!j->escudo) return;

    float pulso = 0.5f + 0.5f * sinf((float)GetTime() * 4.0f);
    DrawTexturePro(j->res.dourada,
                   (Rectangle){0, 0, (float)j->res.dourada.width, (float)j->res.dourada.height},
                   (Rectangle){20, 62, MACA_LARGURA * 0.6f, MACA_ALTURA * 0.6f},
                   (Vector2){0, 0}, 0.0f, WHITE);
    desenharTextoContorno("ESCUDO x1", 20 + (int)(MACA_LARGURA * 0.6f) + 8, 68, 22,
                          Fade(COR_OURO, 0.8f + 0.2f * pulso), COR_OURO_ESC);
}

static int desenharLegendaItem(Texture2D tex, float iconeL, float iconeA,
                               const char *texto, int x, int y, Color cor, Color contorno, bool desenhar)
{
    int larguraTexto = MeasureText(texto, 20);
    if (desenhar) {
        DrawTexturePro(tex, (Rectangle){0, 0, (float)tex.width, (float)tex.height},
                       (Rectangle){(float)x, (float)y, iconeL, iconeA}, (Vector2){0, 0}, 0.0f, WHITE);
        desenharTextoContorno(texto, x + (int)iconeL + 8, y + (int)(iconeA / 2.0f) - 10, 20, cor, contorno);
    }
    return (int)iconeL + 8 + larguraTexto;
}

static void desenharMenu(const Jogo *j)
{
    int recorde;
    estatisticas(j->lista, &recorde);
    float pisca = 0.65f + 0.35f * sinf((float)GetTime() * 4.0f);

    desenharTextoCentralizado("FLAPPY BIRD", 160, 64, COR_OURO, COR_OURO_ESC);
    desenharTextoCentralizado("ENTER - JOGAR", 290, 30, Fade(WHITE, pisca), COR_CONTORNO);
    desenharTextoCentralizado("ESPACO/CLIQUE - PULAR  |  P - PAUSAR", 345, 20,
                              (Color){200, 230, 255, 255}, COR_CONTORNO);

    const char *t1 = "TEMPO LENTO";
    const char *t2 = "ESCUDO x1";
    const char *t3 = "ATRAVESSA CANOS";
    int l1 = desenharLegendaItem(j->res.relogio, 34, 34, t1, 0, 0, WHITE, WHITE, false);
    int l2 = desenharLegendaItem(j->res.dourada, 31, 34, t2, 0, 0, WHITE, WHITE, false);
    int l3 = MeasureText(t3, 20) + 24 + 8;
    int espaco = 36;
    int x = (LARGURA_TELA - (l1 + espaco + l2 + espaco + l3)) / 2;
    desenharLegendaItem(j->res.relogio, 34, 34, t1, x, 400, COR_CIANO, COR_CIANO_ESC, true);
    desenharLegendaItem(j->res.dourada, 31, 34, t2, x + l1 + espaco, 400, COR_OURO, COR_OURO_ESC, true);
    int x3 = x + l1 + espaco + l2 + espaco;
    DrawTexturePro(j->res.fantasma, j->res.origemFantasma, (Rectangle){(float)x3, 400, 24, 34},
                   (Vector2){0, 0}, 0.0f, WHITE);
    desenharTextoContorno(t3, x3 + 32, 407, 20, COR_FANTASMA, COR_FANTASMA_ESC);

    if (recorde > 0)
        desenharTextoCentralizado(TextFormat("Recorde: %d", recorde), 470, 24, COR_OURO, COR_OURO_ESC);
}

static void desenhar(const Jogo *j)
{
    BeginDrawing();

    Camera2D cam = { 0 };
    cam.target = (Vector2){ LARGURA_TELA / 2.0f, ALTURA_TELA / 2.0f };
    cam.offset = cam.target;
    cam.zoom = 1.0f;
    if (j->tremor > 0.0f) {
        cam.offset.x += aleatorio(-j->tremor, j->tremor);
        cam.offset.y += aleatorio(-j->tremor, j->tremor);
        cam.zoom = 1.0f + j->tremor * 0.006f;
    }
    BeginMode2D(cam);
    desenharFundo(j);
    if (j->estado != MENU) {
        desenharCanos(j);
        desenharAuraFantasma(j);
        desenharPassaro(j);
        desenharMeteoros(j);
        desenharParticulas(j);
    }
    EndMode2D();
    if (j->estado != MENU) desenharNoite(j);

    if (j->estado == MENU) {
        desenharMenu(j);
    } else {
        if (j->estado != GAMEOVER) {
            BeginMode2D(cam);
            desenharAuraRelogio(j);
            desenharEscudo(j);
            EndMode2D();
            desenharEfeitoRelogio(j);
            desenharEfeitoFantasma(j);
            desenharFlashDourado(j);
            desenharAvisoCenario(j);
            desenharTextosJogo(j);
        }

        if (j->estado == GAMEOVER) {
            desenharGameOver(j);
        } else {
            int tamPontos = 30 + j->pulsoPontos / 2;
            desenharTextoContorno(TextFormat("Pontos: %d", j->pontos), 20, 20 - j->pulsoPontos / 4,
                                  tamPontos, j->pulsoPontos > 0 ? COR_OURO_CLARO : WHITE, COR_CONTORNO);
            desenharHudEscudo(j);

            if (j->estado == PAUSADO) {
                desenharTextoCentralizado("PAUSADO", 230, 50, WHITE, COR_CONTORNO);
                desenharTextoCentralizado("P - CONTINUAR", 300, 25,
                                          (Color){200, 230, 255, 255}, COR_CONTORNO);
            }
        }
    }
    EndDrawing();
}

int main(void)
{
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT);
    InitWindow(LARGURA_TELA, ALTURA_TELA, "Flappy Bird");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);

    Jogo jogo = {0};
    jogo.estado = MENU;

    if (!carregarRecursos(&jogo.res)) {
        TraceLog(LOG_ERROR, "Falha ao carregar texturas. Confira a pasta ../imagens");
        mostrarErroImagens();
        descarregarRecursos(&jogo.res);
        CloseWindow();
        return 1;
    }

    jogo.lista = criar_lista();
    if (jogo.lista == NULL) {
        TraceLog(LOG_ERROR, "Falha ao criar a lista de pontuacoes.");
        descarregarRecursos(&jogo.res);
        CloseWindow();
        return 1;
    }

    reiniciarJogo(&jogo);

    while (!WindowShouldClose()) {
        atualizar(&jogo);
        desenhar(&jogo);
    }

    descarregarRecursos(&jogo.res);
    destruir_lista(jogo.lista);
    CloseWindow();
    return 0;
}
