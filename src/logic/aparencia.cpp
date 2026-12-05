// aparencia.cpp — luz do Sol, lanterna e materiais (Prática 04: light.c e
// movelight.c) e carregamento de texturas (Prática 05).

#include "logic/aparencia.h"

#include <cstdio>
#include <vector>

static bool g_luzDoSol = true;
static bool g_lanterna = false;

void configurarIluminacao() {
    glEnable(GL_LIGHTING);

    // --- Sol (GL_LIGHT0) ---
    // GL_DIFFUSE é "a cor da luz", GL_SPECULAR é a cor do reflexo e
    // GL_AMBIENT é a contribuição residual dela na cena (ilumina um pouco
    // o lado noturno dos planetas).
    GLfloat ambiente[] = {0.08f, 0.08f, 0.10f, 1.0f};
    GLfloat difusa[]   = {1.0f, 1.0f, 0.95f, 1.0f};
    GLfloat especular[] = {1.0f, 1.0f, 0.95f, 1.0f};
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, difusa);
    glLightfv(GL_LIGHT0, GL_SPECULAR, especular);

    // --- Lanterna (GL_LIGHT1): spotlight, como no exercício do light.c ---
    // Ilumina o lado noturno dos planetas. Começa desligada (tecla G).
    GLfloat semAmbiente[] = {0.0f, 0.0f, 0.0f, 1.0f};
    GLfloat luzLanterna[] = {0.85f, 0.90f, 1.00f, 1.0f};
    glLightfv(GL_LIGHT1, GL_AMBIENT, semAmbiente);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, luzLanterna);
    glLightfv(GL_LIGHT1, GL_SPECULAR, luzLanterna);
    // Atenuação: a luz enfraquece com a distância d,
    // intensidade = 1 / (constante + linear·d + quadrática·d²).
    glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.02f);
    glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.002f);
    // Cone de 20° com a luz mais forte no centro (expoente).
    glLightf(GL_LIGHT1, GL_SPOT_CUTOFF, 20.0f);
    glLightf(GL_LIGHT1, GL_SPOT_EXPONENT, 8.0f);
}

void posicionarLanterna() {
    // movelight.c: a posição da luz é transformada pela MODELVIEW do momento
    // em que é definida. Com a matriz identidade (antes do gluLookAt), ela é
    // guardada em coordenadas da câmera: a luz fica na câmera, apontando
    // para a frente (−Z), e se move junto com ela.
    GLfloat posicao[] = {0.0f, 0.0f, 0.0f, 1.0f};
    GLfloat direcao[] = {0.0f, 0.0f, -1.0f};
    glLightfv(GL_LIGHT1, GL_POSITION, posicao);
    glLightfv(GL_LIGHT1, GL_SPOT_DIRECTION, direcao);
    if (g_lanterna) glEnable(GL_LIGHT1); else glDisable(GL_LIGHT1);
}

void posicionarLuzDoSol() {
    // Depois do gluLookAt, a posição (0, 0, 0, 1) é a do Sol no mundo, e a
    // luz fica presa a ele, e não à câmera. O w = 1 indica luz posicional
    // (lâmpada num ponto); com w = 0 seria uma luz direcional.
    GLfloat posicaoSol[] = {0.0f, 0.0f, 0.0f, 1.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, posicaoSol);
    if (g_luzDoSol) glEnable(GL_LIGHT0); else glDisable(GL_LIGHT0);
}

void definirMaterial(float r, float g, float b) {
    GLfloat difusa[]   = {r, g, b, 1.0f};
    GLfloat ambiente[] = {r * 0.5f, g * 0.5f, b * 0.5f, 1.0f};
    glMaterialfv(GL_FRONT, GL_DIFFUSE, difusa);
    glMaterialfv(GL_FRONT, GL_AMBIENT, ambiente);
}

void definirEspecular(float intensidade, float brilho) {
    GLfloat especular[] = {intensidade, intensidade, intensidade, 1.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, especular);
    glMaterialf(GL_FRONT, GL_SHININESS, brilho);
}

void alternarLuzDoSol() { g_luzDoSol = !g_luzDoSol; }
void alternarLanterna() { g_lanterna = !g_lanterna; }
bool luzDoSolLigada()   { return g_luzDoSol; }
bool lanternaLigada()   { return g_lanterna; }

// ---------------------------------------------------------------------------
// Texturas
// ---------------------------------------------------------------------------
// As imagens estão no formato PPM ("P6"): um cabeçalho de texto com a
// largura, a altura e o valor máximo de cada cor, seguido dos pixels RGB,
// 1 byte por cor, linha por linha de cima para baixo. É um formato simples
// o bastante para ser lido sem biblioteca nenhuma.
static bool lerPPM(const char* caminho, int& largura, int& altura, std::vector<unsigned char>& pixels) {
    FILE* arquivo = std::fopen(caminho, "rb");
    if (!arquivo) return false;
    int maximo = 0;
    bool ok = std::fscanf(arquivo, "P6 %d %d %d", &largura, &altura, &maximo) == 3 && maximo == 255;
    if (ok) {
        std::fgetc(arquivo);   // o espaço em branco depois do cabeçalho
        std::vector<unsigned char> linhas(static_cast<size_t>(largura) * altura * 3);
        ok = std::fread(linhas.data(), 1, linhas.size(), arquivo) == linhas.size();
        // O PPM guarda a primeira linha em cima; o OpenGL espera a primeira
        // linha embaixo (t = 0). Por isso as linhas são viradas.
        pixels.resize(linhas.size());
        size_t tamanhoLinha = static_cast<size_t>(largura) * 3;
        for (int y = 0; y < altura; ++y)
            std::copy(&linhas[y * tamanhoLinha], &linhas[(y + 1) * tamanhoLinha],
                      &pixels[(altura - 1 - y) * tamanhoLinha]);
    }
    std::fclose(arquivo);
    return ok;
}

GLuint carregarTextura(const char* caminho, bool repetir) {
    int largura, altura;
    std::vector<unsigned char> pixels;
    if (!lerPPM(caminho, largura, altura, pixels)) {
        std::fprintf(stderr, "Aviso: não foi possível carregar a textura %s\n", caminho);
        return 0;
    }
    // Mesmos passos do loadTexture() da Prática 05.
    GLuint id;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    GLint modo = repetir ? GL_REPEAT : GL_CLAMP;   // os dois modos vistos no checker.c
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, modo);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, modo);
    // Mipmaps: versões menores da imagem, usadas quando o planeta está longe.
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB, largura, altura, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());
    return id;
}
