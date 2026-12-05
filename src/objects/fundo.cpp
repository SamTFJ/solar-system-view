// fundo.cpp — céu com a Via Láctea (Prática 05) e estrelas (Prática 01: GL_POINTS).

#include "objects/fundo.h"
#include "logic/aparencia.h"
#include "base.h"

#include <cmath>
#include <cstdlib>

const int TOTAL_ESTRELAS = 3000;
static float g_estrelas[TOTAL_ESTRELAS][4];   // x, y, z e brilho de cada estrela
static GLUquadric* g_quadricaCeu = nullptr;
static GLuint      g_texturaCeu = 0;

void criarFundo() {
    std::srand(42);  // semente fixa: o céu é sempre o mesmo
    for (auto& e : g_estrelas) {
        // Ponto aleatório na superfície de uma esfera de raio 900.
        float z = aleatorio(-1.0f, 1.0f);
        float t = aleatorio(0.0f, 2.0f * static_cast<float>(M_PI));
        float r = std::sqrt(1.0f - z * z);
        e[0] = 900.0f * r * std::cos(t);
        e[1] = 900.0f * r * std::sin(t);
        e[2] = 900.0f * z;
        e[3] = aleatorio(0.5f, 1.0f);
    }
    g_quadricaCeu = gluNewQuadric();
    gluQuadricTexture(g_quadricaCeu, GL_TRUE);
    g_texturaCeu = carregarTextura("assets/textures/ceu.ppm");
}

void desenharFundo(const float olho[3]) {
    // O fundo acompanha a câmera: assim parece infinitamente distante e
    // nunca chegamos perto dele. Ele fica a 900-950 unidades da câmera,
    // mais longe que tudo na cena, então o z-buffer o deixa sempre atrás.
    glPushMatrix();
    glTranslatef(olho[0], olho[1], olho[2]);
    glDisable(GL_LIGHTING);   // o céu não recebe a luz do Sol

    if (g_texturaCeu) {
        // Esfera gigante com a textura da Via Láctea, vista por dentro.
        glPushMatrix();
        glRotatef(60.0f, 1.0f, 0.0f, 0.0f);   // a Via Láctea é inclinada em relação aos planetas
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, g_texturaCeu);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        glColor3f(0.55f, 0.55f, 0.60f);       // mais escura, para não competir com os planetas
        int fatias = detalhe(48), pilhas = detalhe(24);
        gluSphere(g_quadricaCeu, 950.0, fatias, pilhas);
        g_poligonos += fatias * pilhas;
        glDisable(GL_TEXTURE_2D);
        glPopMatrix();
    }

    glBegin(GL_POINTS);
    for (const auto& e : g_estrelas) {
        glColor3f(e[3], e[3], e[3] * 0.95f);
        glVertex3f(e[0], e[1], e[2]);
    }
    glEnd();

    glEnable(GL_LIGHTING);
    glPopMatrix();
}
