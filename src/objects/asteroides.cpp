// asteroides.cpp — rochas irregulares: o cinturão de asteroides e os
// asteroides que passam pela cena.

#include "objects/asteroides.h"
#include "logic/aparencia.h"

#include <cmath>
#include <vector>

static const float PI = static_cast<float>(M_PI);

// ===========================================================================
// Malha de rocha: uma esfera "amassada". O raio em cada direção é 1 mais uma
// soma de ondas (senos) com frequências e fases sorteadas. Como é uma função
// suave da direção, a mesma rocha pode ser desenhada com mais ou menos
// polígonos (teclas [ e ]) sem mudar de forma.
// ===========================================================================
static const int MALHAS = 3;
struct Onda { float m, n, fase1, fase2, altura; };
static Onda   g_ondas[MALHAS][3];
static GLuint g_texturaRocha = 0;

// Raio da rocha "malha" na direção (te = longitude, fi = latitude a partir
// do polo). O fator sen(fi) zera as ondas nos polos, para não abrir buraco.
static float raioDaRocha(int malha, float te, float fi) {
    float r = 1.0f;
    for (const Onda& o : g_ondas[malha])
        r += std::sin(fi) * o.altura * std::sin(o.m * te + o.fase1) * std::cos(o.n * fi + o.fase2);
    return r;
}

// Um vértice da rocha, já no tamanho dela. A normal aponta para fora, na
// direção do vértice (a iluminação da Prática 04 precisa dela com
// comprimento 1, por isso o tamanho é aplicado aqui e não com glScalef).
static void vertice(int malha, int i, int j, int lat, int lon, float tamanho) {
    float fi = PI * i / lat, te = 2.0f * PI * j / lon;
    float n[3] = {std::sin(fi) * std::cos(te), std::cos(fi), -std::sin(fi) * std::sin(te)};
    float r = raioDaRocha(malha, te, fi) * tamanho;
    glNormal3fv(n);
    glTexCoord2f(static_cast<float>(j) / lon, 1.0f - static_cast<float>(i) / lat);
    glVertex3f(n[0] * r, n[1] * r, n[2] * r);
}

// ===========================================================================
// Pedras: as do cinturão ficam paradas (o cinturão inteiro gira); as
// viajantes atravessam a cena e reaparecem em outro lugar.
// ===========================================================================
struct Pedra {
    float pos[3], vel[3];   // posição e velocidade (unidades por segundo)
    float eixo[3], angulo, giro;
    float tamanho, cor[3];
    int   malha;
};

static std::vector<Pedra> g_cinturao, g_viajantes;
static bool g_mostrarViajantes = true;
static const float RAIO_CENA = 70.0f;

static void desenharPedra(const Pedra& p) {
    glPushMatrix();
    glTranslatef(p.pos[0], p.pos[1], p.pos[2]);
    glRotatef(p.angulo, p.eixo[0], p.eixo[1], p.eixo[2]);   // orientação (e cambalhota)
    definirMaterial(p.cor[0], p.cor[1], p.cor[2]);
    int lat = detalhe(8), lon = detalhe(12);   // muda com as teclas [ e ]
    for (int i = 0; i < lat; ++i) {
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= lon; ++j) {
            vertice(p.malha, i, j, lat, lon, p.tamanho);
            vertice(p.malha, i + 1, j, lat, lon, p.tamanho);
        }
        glEnd();
    }
    g_poligonos += lat * lon;
    glPopMatrix();
}

// Sorteia forma, tamanho, cor e giro de uma pedra.
static void sortearAparencia(Pedra& p, float tamanhoMin, float tamanhoMax) {
    for (float& e : p.eixo) e = aleatorio(-1.0f, 1.0f);
    p.angulo = aleatorio(0.0f, 360.0f);
    p.giro = aleatorio(-90.0f, 90.0f);
    p.tamanho = aleatorio(tamanhoMin, tamanhoMax);
    float tom = aleatorio(0.45f, 0.85f);
    p.cor[0] = tom; p.cor[1] = tom * 0.9f; p.cor[2] = tom * 0.78f;
    p.malha = std::rand() % MALHAS;
}

// Uma viajante nasce na borda da cena e vai na direção de um ponto qualquer
// perto do plano dos planetas, atravessando o sistema. No começo do
// programa ("espalhar"), já começa no meio do caminho.
static void sortearViajante(Pedra& p, bool espalhar) {
    float inicio[3] = {aleatorio(-1, 1), aleatorio(-0.4f, 0.4f), aleatorio(-1, 1)};
    normalizar(inicio);
    float alvo[3] = {aleatorio(-25, 25), aleatorio(-3, 3), aleatorio(-25, 25)};
    float dir[3];
    for (int i = 0; i < 3; ++i) dir[i] = alvo[i] - inicio[i] * RAIO_CENA;
    normalizar(dir);
    float velocidade = aleatorio(2.5f, 6.0f);
    float andado = espalhar ? aleatorio(0.0f, 1.6f * RAIO_CENA) : 0.0f;
    for (int i = 0; i < 3; ++i) {
        p.pos[i] = inicio[i] * RAIO_CENA + dir[i] * andado;
        p.vel[i] = dir[i] * velocidade;
    }
    sortearAparencia(p, 0.2f, 0.45f);
}

void criarAsteroides(GLuint texturaCrateras) {
    g_texturaRocha = texturaCrateras;
    for (auto& ondas : g_ondas)
        for (Onda& o : ondas)
            o = {static_cast<float>(1 + std::rand() % 3), static_cast<float>(1 + std::rand() % 3),
                 aleatorio(0.0f, 2.0f * PI), aleatorio(0.0f, 2.0f * PI), aleatorio(0.06f, 0.16f)};

    // Cinturão: 300 pedrinhas entre Marte (14,5) e Júpiter (22).
    g_cinturao.resize(300);
    for (Pedra& p : g_cinturao) {
        float angulo = aleatorio(0.0f, 2.0f * PI), raio = aleatorio(17.0f, 19.8f);
        p.pos[0] = raio * std::cos(angulo);
        p.pos[1] = aleatorio(-0.35f, 0.35f);
        p.pos[2] = -raio * std::sin(angulo);
        sortearAparencia(p, 0.025f, 0.075f);
    }

    g_viajantes.resize(6);
    for (Pedra& p : g_viajantes) sortearViajante(p, true);
}

// Liga a textura de crateras em todas as pedras desenhadas em seguida.
static void ligarTextura() {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, g_texturaRocha);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
}

void desenharCinturao(double dias) {
    // O cinturão inteiro gira em volta do Sol. Período médio no meio dele
    // (~2,8 UA): cerca de 4,6 anos.
    glPushMatrix();
    glRotatef(static_cast<float>(std::fmod(dias * 360.0 / 1680.0, 360.0)), 0.0f, 1.0f, 0.0f);
    ligarTextura();
    for (const Pedra& p : g_cinturao) desenharPedra(p);
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();
}

void desenharAsteroides() {
    if (!g_mostrarViajantes) return;
    ligarTextura();
    for (const Pedra& p : g_viajantes) desenharPedra(p);
    glDisable(GL_TEXTURE_2D);
}

void atualizarAsteroides(float dt) {
    for (Pedra& p : g_viajantes) {
        for (int i = 0; i < 3; ++i) p.pos[i] += p.vel[i] * dt;
        p.angulo += p.giro * dt;
        // Saiu da cena (longe e se afastando)? Nasce outra em outro lugar.
        float distancia = std::sqrt(p.pos[0] * p.pos[0] + p.pos[1] * p.pos[1] + p.pos[2] * p.pos[2]);
        float saindo = p.pos[0] * p.vel[0] + p.pos[1] * p.vel[1] + p.pos[2] * p.vel[2];
        if (distancia > RAIO_CENA && saindo > 0.0f) sortearViajante(p, false);
    }
}

void alternarAsteroides() { g_mostrarViajantes = !g_mostrarViajantes; }
