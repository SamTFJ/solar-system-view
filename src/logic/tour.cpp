// tour.cpp — o tour guiado pelo Sistema Solar (Prática 06: curvas paramétricas).
//
// Cada trecho do voo é uma curva de Bézier cúbica com 4 pontos de controle:
//
//   B(s) = (1-s)³·P0 + 3(1-s)²s·P1 + 3(1-s)s²·P2 + s³·P3,   s ∈ [0, 1]
//
//   P0 = onde a câmera está agora
//   P1 = P0 + tangente atual: a curva SAI na direção em que a câmera já
//        estava indo, então um trecho emenda no outro sem quina
//   P2 = um ponto um pouco antes do destino, para a chegada ser de frente
//   P3 = o ponto de onde vamos ver o astro (do lado iluminado)
//
// O astro continua andando na órbita durante o voo. Por isso P2 e P3 são
// guardados em relação ao centro dele e recalculados a cada quadro.
//
// Suavização: em vez de andar com s = t (velocidade constante), usamos
// s = 3t² − 2t³. A derivada é zero em t = 0 e t = 1: a câmera sai devagar,
// acelera no meio e freia perto do planeta.

#include "logic/tour.h"
#include "logic/camera.h"
#include "objects/planets/planetas.h"
#include "logic/desvio.h"
#include "objects/astro.h"
#include "objects/estacao.h"
#include "base.h"

#include <algorithm>
#include <cmath>

static const float GRAUS = static_cast<float>(M_PI) / 180.0f;
static const float GIRO_NO_ASTRO = 30.0f;   // graus por segundo: uma volta em 12 s
static const float PITCH_CHEGADA = 15.0f;

static EstadoTour g_estado = TOUR_DESLIGADO;
static int   g_parada = 0;
static float g_t = 0.0f;              // progresso do voo (tempo normalizado, 0 a 1)
static float g_duracaoVoo = 5.0f;
static float g_giroFeito = 0.0f;      // quanto a câmera já girou em volta do astro (graus)
static float g_tempoTexto = 0.0f;     // segundos desde o começo do texto do fim do tour
static float g_yawEstacao = 0.0f;     // ângulo da câmera em volta da estação

static float g_P0[3], g_P1[3];        // fixos no mundo
static float g_P2rel[3], g_P3rel[3];  // relativos ao centro do astro de destino
static float g_alvoInicial[3];        // para onde a câmera olhava ao sair
static float g_yawChegada = 0.0f, g_distanciaChegada = 10.0f;

// Suavização: 3t² − 2t³ (smoothstep).
static float suavizar(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

static float comprimento(const float v[3]) {
    return std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

// Centro do destino: um planeta (ou o Sol), ou a Estrela da Morte.
static void centroDoAstro(int indice, float saida[3]) {
    if (indice == PARADA_ESTACAO) estacaoPosicao(saida);
    else posicaoNoMundo(g_astros[indice], saida);
}

// Pontos de controle atuais, em coordenadas do mundo.
static void pontosAtuais(float P[4][3]) {
    float c[3];
    centroDoAstro(g_parada, c);
    for (int i = 0; i < 3; ++i) {
        P[0][i] = g_P0[i];
        P[1][i] = g_P1[i];
        P[2][i] = c[i] + g_P2rel[i];
        P[3][i] = c[i] + g_P3rel[i];
    }
}

// Avalia a Bézier cúbica no parâmetro s (a fórmula do topo do arquivo).
static void bezier(const float P[4][3], float s, float saida[3]) {
    float u = 1.0f - s;
    float b0 = u * u * u, b1 = 3 * u * u * s, b2 = 3 * u * s * s, b3 = s * s * s;
    for (int i = 0; i < 3; ++i)
        saida[i] = b0 * P[0][i] + b1 * P[1][i] + b2 * P[2][i] + b3 * P[3][i];
}

// Direção em que a câmera está se movendo agora (para a curva sair suave).
static void tangenteAtual(float saida[3]) {
    const Camera& c = g_camera;
    if (c.modo == CAMERA_SEGUIR) {
        // Derivada da posição em volta do astro em relação ao yaw: a câmera
        // estava girando, então sai pela tangente do círculo.
        float y = c.orbitaYaw * GRAUS, p = c.orbitaPitch * GRAUS;
        saida[0] =  std::cos(p) * std::cos(y);
        saida[1] =  0.0f;
        saida[2] = -std::cos(p) * std::sin(y);
    } else {
        // Câmera livre (ou no meio de outro voo): para onde ela está olhando.
        for (int i = 0; i < 3; ++i) saida[i] = c.alvo[i] - c.olho[i];
    }
    float n = comprimento(saida);
    if (n > 1e-5f) for (int i = 0; i < 3; ++i) saida[i] /= n;
}

// Faz a curva atual contornar os astros. Os astros continuam andando
// durante o voo, então isso é refeito a cada quadro: se um planeta se
// aproxima do caminho, o caminho se afasta dele aos poucos.
static void desviarCurva() {
    float P[4][3], centro[3];
    pontosAtuais(P);
    if (!desviarDosAstros(P)) return;
    centroDoAstro(g_parada, centro);
    for (int i = 0; i < 3; ++i) {
        g_P1[i] = P[1][i];
        g_P2rel[i] = P[2][i] - centro[i];
    }
}

// Monta a curva de Bézier da posição atual até o astro "destino".
static void prepararVoo(int destino) {
    float tangente[3];
    tangenteAtual(tangente);

    g_parada = destino;
    g_estado = TOUR_VOANDO;
    g_t = 0.0f;
    mostrarEstacao(destino == PARADA_ESTACAO);   // a estação só aparece no fim

    for (int i = 0; i < 3; ++i) {
        g_P0[i] = g_camera.olho[i];
        g_alvoInicial[i] = g_camera.alvo[i];
    }

    // P3: ponto de vista do lado iluminado, a uma distância que mostra as luas.
    float centro[3], P3[3];
    centroDoAstro(destino, centro);
    if (destino == PARADA_ESTACAO) {
        // A estação: chega pelo lado do Sol (de frente para o prato).
        g_yawChegada = std::atan2(-centro[0], -centro[2]) / GRAUS + 25.0f;
        g_distanciaChegada = estacaoRaio() * 4.0f;
    } else {
        g_yawChegada = anguloLadoIluminado(destino);
        g_distanciaChegada = distanciaParaVer(destino);
    }
    pontoEmVolta(centro, g_yawChegada, PITCH_CHEGADA, g_distanciaChegada, P3);

    float distanciaTotal[3] = {P3[0] - g_P0[0], P3[1] - g_P0[1], P3[2] - g_P0[2]};
    float d = comprimento(distanciaTotal);

    // P1: continua na direção em que a câmera já ia (emenda suave).
    float alcanceSaida = std::min(0.3f * d, 25.0f);
    for (int i = 0; i < 3; ++i) g_P1[i] = g_P0[i] + tangente[i] * alcanceSaida;

    // P2: atrás de P3, mais afastado do astro e um pouco acima. A câmera
    // chega "de frente", aproximando-se do astro.
    for (int i = 0; i < 3; ++i) {
        g_P3rel[i] = P3[i] - centro[i];
        g_P2rel[i] = g_P3rel[i] * 2.2f;
    }
    g_P2rel[1] += g_distanciaChegada * 0.6f;

    // A curva não pode atravessar nenhum astro: se atravessar, P1 e P2 são
    // empurrados para fora (logic/desvio.cpp).
    desviarCurva();

    // Voos mais longos demoram mais, mas sempre entre 3 e 8 segundos.
    g_duracaoVoo = std::clamp(2.5f + d / 12.0f, 3.0f, 8.0f);

    g_camera.modo = CAMERA_TOUR;
}

void tourIniciar() { prepararVoo(0); }

void tourParar() {
    if (g_estado == TOUR_DESLIGADO) return;
    g_estado = TOUR_DESLIGADO;
    mostrarEstacao(false);
    cameraLivre();
}

// Depois de Netuno: a câmera para, a cena some e começa o texto.
static void iniciarTexto() {
    g_estado = TOUR_TEXTO;
    g_tempoTexto = 0.0f;
    posicionarEstacao();
    g_camera.modo = CAMERA_TOUR;   // a câmera fica parada (o mouse não mexe)
}

void tourAvancar(int passo) {
    bool naEstacao = g_parada == PARADA_ESTACAO;
    if (g_estado == TOUR_DESLIGADO) tourIniciar();
    else if (g_estado == TOUR_TEXTO) passo > 0 ? prepararVoo(PARADA_ESTACAO) : prepararVoo(8);
    else if (naEstacao) prepararVoo(passo > 0 ? 0 : 8);              // fim: volta ao Sol ou a Netuno
    else if (g_parada == 8 && passo > 0) iniciarTexto();             // N em Netuno: o fim do tour
    else prepararVoo((g_parada + passo + TOTAL_PARADAS) % TOTAL_PARADAS);
}

void tourAtualizar(float dt) {
    switch (g_estado) {
    case TOUR_DESLIGADO:
        return;

    case TOUR_VOANDO: {
        g_t = std::min(1.0f, g_t + dt / g_duracaoVoo);
        desviarCurva();
        float P[4][3];
        pontosAtuais(P);
        bezier(P, suavizar(g_t), g_camera.olho);

        // O olhar vira para o centro do astro um pouco antes de chegar.
        float centro[3];
        centroDoAstro(g_parada, centro);
        float virar = suavizar(g_t * 1.6f);
        for (int i = 0; i < 3; ++i)
            g_camera.alvo[i] = g_alvoInicial[i] + (centro[i] - g_alvoInicial[i]) * virar;

        if (g_t >= 1.0f && g_parada == PARADA_ESTACAO) {
            // Chegou à estação: a câmera continua sendo guiada pelo tour.
            g_estado = TOUR_ESTACAO;
            g_giroFeito = 0.0f;
            g_yawEstacao = g_yawChegada;
        } else if (g_t >= 1.0f) {
            // Chegou: passa para a câmera de seguir, exatamente no mesmo ponto.
            g_estado = TOUR_NO_ASTRO;
            g_giroFeito = 0.0f;
            g_camera.modo = CAMERA_SEGUIR;
            g_camera.indiceAlvo = g_parada;
            g_camera.distancia = g_distanciaChegada;
            g_camera.orbitaYaw = g_yawChegada;
            g_camera.orbitaPitch = PITCH_CHEGADA;
        }
        break;
    }

    case TOUR_NO_ASTRO: {
        // Dá uma volta completa em volta do astro (mostrando as luas) e para
        // de novo no lado iluminado, esperando a tecla N ou P.
        float passo = std::min(GIRO_NO_ASTRO * dt, 360.0f - g_giroFeito);
        g_camera.orbitaYaw += passo;
        g_giroFeito += passo;
        break;
    }

    case TOUR_TEXTO:
        // Depois do texto, voa sozinho até a estação.
        g_tempoTexto += dt;
        if (g_tempoTexto >= DURACAO_TEXTO) prepararVoo(PARADA_ESTACAO);
        break;

    case TOUR_ESTACAO: {
        // Uma volta em volta da estação, como nos planetas, e espera N ou P.
        float passo = std::min(GIRO_NO_ASTRO * dt, 360.0f - g_giroFeito);
        g_yawEstacao += passo;
        g_giroFeito += passo;
        float centro[3];
        estacaoPosicao(centro);
        pontoEmVolta(centro, g_yawEstacao, PITCH_CHEGADA, g_distanciaChegada, g_camera.olho);
        for (int i = 0; i < 3; ++i) g_camera.alvo[i] = centro[i];
        break;
    }
    }
}

bool       tourAtivo()  { return g_estado != TOUR_DESLIGADO; }
EstadoTour tourEstado() { return g_estado; }
int        tourParada() { return g_parada; }
float      tourTempoTexto() { return g_tempoTexto; }

bool tourPontosDeControle(float saida[4][3]) {
    if (!tourAtivo() || g_estado == TOUR_TEXTO) return false;
    pontosAtuais(saida);
    return true;
}

void tourDesenharCurva() {
    if (!tourAtivo() || g_estado == TOUR_TEXTO) return;
    float P[4][3];
    pontosAtuais(P);
    glDisable(GL_LIGHTING);

    // Prática 06 (bezcurve.c): o próprio OpenGL avalia a curva a partir dos
    // pontos de controle. glMap1f cria o "evaluator" e cada glEvalCoord1f(u)
    // gera o vértice da curva no parâmetro u. Mais amostras = curva mais lisa.
    const int AMOSTRAS = 60;
    glMap1f(GL_MAP1_VERTEX_3, 0.0f, 1.0f, 3, 4, &P[0][0]);
    glEnable(GL_MAP1_VERTEX_3);
    glColor3f(1.0f, 0.75f, 0.2f);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= AMOSTRAS; ++i)
        glEvalCoord1f(static_cast<GLfloat>(i) / AMOSTRAS);
    glEnd();
    glDisable(GL_MAP1_VERTEX_3);

    // Polígono de controle (linha fraca) e os 4 pontos de controle, como no
    // bezcurve.c.
    glColor3f(0.40f, 0.40f, 0.50f);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i < 4; ++i) glVertex3fv(P[i]);
    glEnd();
    glPointSize(5.0f);
    glColor3f(1.0f, 0.3f, 0.3f);
    glBegin(GL_POINTS);
    for (int i = 0; i < 4; ++i) glVertex3fv(P[i]);
    glEnd();
    glPointSize(1.0f);

    glEnable(GL_LIGHTING);
}
