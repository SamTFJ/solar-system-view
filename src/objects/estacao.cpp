// estacao.cpp — a Estrela da Morte, estação de batalha do fim do tour.
//
// É só uma esfera feita à mão (GL_QUAD_STRIP) com uma textura (Prática 05):
// uma imagem equirretangular da superfície, com a trincheira no equador e o
// prato pintado acima dela. A esfera é girada para o prato da imagem ficar
// virado para o lado de onde a câmera chega.

#include "objects/estacao.h"
#include "logic/aparencia.h"
#include "objects/planets/planetas.h"

#include <cmath>

static const float PI = static_cast<float>(M_PI);
static const float GRAUS = PI / 180.0f;
static const float RAIO = 3.0f;

// Base da esfera: N é o polo norte da textura (a trincheira fica no
// equador) e E1, E2 completam a base. Ela é inclinada para o prato pintado,
// que fica 21,6° acima da trincheira, cair exatamente no eixo +Z.
static const float SL = 0.368f, CL = 0.930f;   // seno e cosseno de 21,6°
static const float N[3]  = {0.0f, CL, SL};
static const float E1[3] = {1.0f, 0.0f, 0.0f};
static const float E2[3] = {0.0f, SL, -CL};
static const float S_PRATO = 0.324f;   // coluna da imagem onde está o prato desenhado

static float  g_posicao[3] = {0.0f, 6.0f, -85.0f};
static float  g_eixoYaw = 0.0f, g_eixoPitch = 0.0f;   // para onde o prato aponta
static bool   g_visivel = false;
static GLuint g_textura = 0;
static Astro  g_info;

// ---------------------------------------------------------------------------
// Criação e posição
// ---------------------------------------------------------------------------
void criarEstacao() {
    g_textura = carregarTextura(caminhoTextura("estrela_da_morte.ppm").c_str(), true);

    g_info.nome = "Estrela da Morte";
    g_info.raio = RAIO;
    g_info.gravidadeRelativa = 0.0f;   // sem dados reais: o painel não mostra gravidade
    g_info.curiosidades = {
        "Uma homenagem a Star Wars: a estação de batalha do Império não existe no Sistema Solar.",
        "É uma esfera com uma única textura: o prato e a trincheira são só a imagem (Prática 05).",
        "Fica além de Netuno, onde a luz do Sol leva mais de 4 horas para chegar.",
    };
}

void posicionarEstacao() {
    // Na direção de Netuno, a 85 unidades do Sol (Netuno orbita a 45 e os
    // asteroides que passam nascem a 70) e um pouco acima do plano.
    float p[3];
    posicaoNoMundo(g_astros[8], p);
    float n = std::sqrt(p[0] * p[0] + p[2] * p[2]);
    g_posicao[0] = p[0] / n * 85.0f;
    g_posicao[1] = 6.0f;
    g_posicao[2] = p[2] / n * 85.0f;
    // O prato aponta para o lado do Sol (de onde a câmera chega), um pouco para cima.
    float a[3] = {-g_posicao[0], -g_posicao[1] + 40.0f, -g_posicao[2]};
    normalizar(a);
    g_eixoYaw = std::atan2(a[0], a[2]) / GRAUS;
    g_eixoPitch = std::asin(a[1]) / GRAUS;
}

void  estacaoPosicao(float saida[3]) { for (int i = 0; i < 3; ++i) saida[i] = g_posicao[i]; }
float estacaoRaio() { return RAIO; }
void  mostrarEstacao(bool visivel) { g_visivel = visivel; }
bool  estacaoVisivel() { return g_visivel; }
const Astro& estacaoInfo() { return g_info; }

// ---------------------------------------------------------------------------
// Desenho (no sistema local da estação: o prato pintado fica no eixo +Z)
// ---------------------------------------------------------------------------
// Vértice da esfera no ponto (s, t) da imagem: t dá a latitude (0 = polo sul,
// 1 = polo norte) e s a longitude, como num planeta.
static void verticeEsfera(float s, float t) {
    float lat = (t - 0.5f) * PI;
    float lon = ((s - S_PRATO) * 360.0f - 90.0f) * GRAUS;   // s = S_PRATO cai no eixo +Z
    float n[3];
    for (int k = 0; k < 3; ++k)
        n[k] = std::cos(lat) * (std::cos(lon) * E1[k] + std::sin(lon) * E2[k]) + std::sin(lat) * N[k];
    glNormal3fv(n);
    glTexCoord2f(s, t);
    glVertex3f(n[0] * RAIO, n[1] * RAIO, n[2] * RAIO);
}

static void desenharEsfera() {
    int pilhas = detalhe(32), fatias = detalhe(48);
    for (int i = 0; i < pilhas; ++i) {
        float t0 = static_cast<float>(i) / pilhas, t1 = static_cast<float>(i + 1) / pilhas;
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= fatias; ++j) {
            float s = static_cast<float>(j) / fatias;
            verticeEsfera(s, t1);
            verticeEsfera(s, t0);
        }
        glEnd();
    }
    g_poligonos += pilhas * fatias;
}

void desenharEstacao() {
    if (!g_visivel) return;
    glPushMatrix();
    glTranslatef(g_posicao[0], g_posicao[1], g_posicao[2]);
    // Gira o sistema local para o eixo +Z (o prato pintado) apontar na direção escolhida.
    glRotatef(g_eixoYaw, 0.0f, 1.0f, 0.0f);
    glRotatef(-g_eixoPitch, 1.0f, 0.0f, 0.0f);

    definirEspecular(0.25f, 20.0f);
    definirMaterial(0.80f, 0.80f, 0.84f);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, g_textura);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    desenharEsfera();
    glDisable(GL_TEXTURE_2D);
    definirEspecular(0.0f, 0.0f);
    glPopMatrix();
}
