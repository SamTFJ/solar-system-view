// interface.cpp — minimapa (Prática 02) e textos no terminal.

#include "interface.h"
#include "logic/camera.h"
#include "logic/tour.h"
#include "objects/planets/planetas.h"

#include <cmath>
#include <cstdio>

// ===========================================================================
// Minimapa: vista de cima com projeção ortográfica
// ===========================================================================
static const int   TAMANHO_MINIMAPA = 240, MARGEM_MINIMAPA = 16;
static const float R = 50.0f;   // metade da área mostrada (até depois de Netuno)

// Hexágono preenchido (como no exercício do hello.c), no plano XZ.
static void hexagono(const float c[3], float raio) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < 6; ++i) {
        float a = static_cast<float>(M_PI) / 3.0f * i;
        glVertex3f(c[0] + raio * std::cos(a), 0.0f, c[2] - raio * std::sin(a));
    }
    glEnd();
}

// Curva de Bézier com glMap1f + glEvalCoord1f (Prática 06, bezcurve.c),
// igual à da cena principal, e os pontos de controle.
static void curvaNoMinimapa(float P[4][3], float r, float g, float b) {
    const int AMOSTRAS = 40;
    glMap1f(GL_MAP1_VERTEX_3, 0.0f, 1.0f, 3, 4, &P[0][0]);
    glEnable(GL_MAP1_VERTEX_3);
    glColor3f(r, g, b);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= AMOSTRAS; ++i)
        glEvalCoord1f(static_cast<GLfloat>(i) / AMOSTRAS);
    glEnd();
    glDisable(GL_MAP1_VERTEX_3);
    glPointSize(4.0f);
    glColor3f(1.0f, 0.3f, 0.3f);
    glBegin(GL_POINTS);
    for (int i = 0; i < 4; ++i) glVertex3fv(P[i]);
    glEnd();
    glPointSize(1.0f);
}

void desenharMinimapa(int largura, int altura, bool mostrarCurvas) {
    // Segundo viewport: só o cantinho inferior direito da janela.
    glViewport(largura - TAMANHO_MINIMAPA - MARGEM_MINIMAPA, MARGEM_MINIMAPA,
               TAMANHO_MINIMAPA, TAMANHO_MINIMAPA);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);   // no mapa, o que é desenhado por último fica por cima

    // Projeção ortográfica: sem perspectiva, as distâncias ficam em escala,
    // como num mapa.
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(-R, R, -R, R, -200.0, 200.0);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    // Câmera bem acima do Sol, olhando para baixo; "cima" na tela é o −Z da
    // cena (como no exercício de ver o cubo de cima, no cube.c).
    gluLookAt(0.0, 100.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, -1.0);

    // Fundo escuro e moldura.
    glColor3f(0.02f, 0.03f, 0.07f);
    glBegin(GL_QUADS);
    glVertex3f(-R, 0, -R); glVertex3f(-R, 0, R); glVertex3f(R, 0, R); glVertex3f(R, 0, -R);
    glEnd();
    glColor3f(0.5f, 0.6f, 0.9f);
    glBegin(GL_LINE_LOOP);
    glVertex3f(-R + 0.3f, 0, -R + 0.3f); glVertex3f(-R + 0.3f, 0, R - 0.3f);
    glVertex3f(R - 0.3f, 0, R - 0.3f);   glVertex3f(R - 0.3f, 0, -R + 0.3f);
    glEnd();

    // Órbitas e planetas (o Sol maior, os gigantes médios, os outros pequenos).
    glColor3f(0.22f, 0.25f, 0.35f);
    for (size_t i = 1; i < g_astros.size(); ++i) desenharOrbita(g_astros[i]);
    for (size_t i = 0; i < g_astros.size(); ++i) {
        const Astro& a = g_astros[i];
        float p[3];
        posicaoNoMundo(a, p);
        glColor3fv(a.cor);
        hexagono(p, i == 0 ? 2.2f : (a.raio > 0.7f ? 1.4f : 0.9f));
    }

    float P[4][3];
    if (mostrarCurvas && tourPontosDeControle(P))  curvaNoMinimapa(P, 1.0f, 0.75f, 0.2f);

    // A câmera: um triângulo branco apontando para onde ela olha.
    float f[3] = {g_camera.alvo[0] - g_camera.olho[0], 0.0f, g_camera.alvo[2] - g_camera.olho[2]};
    float n = std::sqrt(f[0] * f[0] + f[2] * f[2]);
    if (n > 1e-5f) { f[0] /= n; f[2] /= n; } else { f[0] = 0.0f; f[2] = -1.0f; }
    float o[3] = {g_camera.olho[0], 0.0f, g_camera.olho[2]};
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLES);
    glVertex3f(o[0] + f[0] * 3.0f, 0.0f, o[2] + f[2] * 3.0f);   // ponta
    glVertex3f(o[0] - f[2] * 1.3f, 0.0f, o[2] + f[0] * 1.3f);
    glVertex3f(o[0] + f[2] * 1.3f, 0.0f, o[2] - f[0] * 1.3f);
    glEnd();

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();

    // Volta o viewport da janela inteira.
    glViewport(0, 0, largura, altura);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}

// ===========================================================================
// Terminal: ajuda, painel do tour e avisos
// ===========================================================================
// Número com vírgula decimal, no padrão brasileiro (ex.: 1,52).
static std::string numeroBR(double valor, int casas) {
    char texto[64];
    std::snprintf(texto, sizeof texto, "%.*f", casas, valor);
    std::string resultado = texto;
    for (char& c : resultado) if (c == '.') c = ',';
    return resultado;
}

// Duração em dias, horas ou anos, o que for mais fácil de ler.
static std::string duracao(double dias) {
    dias = std::fabs(dias);
    if (dias < 2.0)    return numeroBR(dias * 24.0, 1) + " horas";
    if (dias < 730.0)  return numeroBR(dias, 1) + " dias";
    return numeroBR(dias / 365.256, 1) + " anos";
}

void imprimirAjuda() {
    std::printf(
        "\n=== Tour pelo Sistema Solar ===\n"
        "Câmera:   W A S D mover | Q E descer/subir | I J K L ou arrastar o mouse: olhar (ou girar em volta)\n"
        "          1 a 8 seguir planeta | 0 seguir o Sol | 9 câmera livre\n"
        "Tour:     T começar/sair | N próximo | P anterior | C mostrar a curva de Bézier\n"
        "Tempo:    Espaço pausar | + / - acelerar/desacelerar | R voltar o tempo\n"
        "Cena:     O órbitas | B cinturão | X asteroides passando | H minimapa\n"
        "Práticas: Z z-buffer | F flat/smooth | [ ] polígonos dos objetos | V perspectiva/ortográfica\n"
        "          U luz do Sol | G lanterna (spotlight) | Y modo de textura\n"
        "M dicas na tela | Tab música de fundo | Esc sair\n\n");
    std::fflush(stdout);
}

void imprimirPainel(const Astro& astro, float pesoKg, float idadeAnos) {
    bool ehSol = astro.distancia == 0.0f;
    std::printf("\n------------------------------------------------------------\n");
    std::printf("  %s\n", astro.nome.c_str());
    std::printf("------------------------------------------------------------\n");
    if (astro.diametroKm <= 0.0f) {   // a Estrela da Morte: sem dados reais, só as curiosidades
        for (const std::string& c : astro.curiosidades) std::printf("  - %s\n", c.c_str());
        std::printf("\n  (N volta ao Sol | P volta a Netuno | T sai do tour)\n");
        std::fflush(stdout);
        return;
    }
    std::printf("  Diâmetro: %s km\n", numeroBR(astro.diametroKm, 0).c_str());
    if (!ehSol) {
        std::printf("  Distância do Sol: %s UA (%s milhões de km)\n",
                    numeroBR(astro.distanciaRealUA, 2).c_str(),
                    numeroBR(astro.distanciaRealUA * 149.6, 1).c_str());
        std::printf("  Ano (volta no Sol): %s\n", duracao(astro.periodoOrbita).c_str());
    }
    std::printf("  Rotação: %s%s\n", duracao(astro.periodoRotacao).c_str(),
                astro.periodoRotacao < 0.0f ? " (ao contrário!)" : "");
    std::printf("  Inclinação do eixo: %s°\n", numeroBR(astro.inclinacaoEixo, 1).c_str());
    std::printf("  Gravidade: %s × a da Terra\n", numeroBR(astro.gravidadeRelativa, 2).c_str());
    if (!astro.luas.empty()) {
        std::string nomes;
        for (const Astro& lua : astro.luas) nomes += (nomes.empty() ? "" : ", ") + lua.nome;
        std::printf("  Luas mostradas: %s\n", nomes.c_str());
    }

    // Ideias do grupo: peso, idade e tempo da luz.
    std::string em = astro.nome == "Terra" ? "na " : astro.nome == "Sol" ? "no " : "em ";
    std::printf("\n  Você %s%s:\n", em.c_str(), astro.nome.c_str());
    std::printf("  - Uma balança marcaria %s kg (%s kg na Terra)\n",
                numeroBR(pesoKg * astro.gravidadeRelativa, 1).c_str(), numeroBR(pesoKg, 0).c_str());
    if (!ehSol) {
        double anosDoPlaneta = astro.periodoOrbita / 365.256;
        std::printf("  - Sua idade: %s anos daqui (%s anos terrestres)\n",
                    numeroBR(idadeAnos / anosDoPlaneta, 1).c_str(), numeroBR(idadeAnos, 0).c_str());
        // A luz leva 499 segundos para percorrer 1 UA.
        double segundos = astro.distanciaRealUA * 499.0;
        int h = static_cast<int>(segundos / 3600), m = static_cast<int>(std::fmod(segundos, 3600) / 60);
        int s = static_cast<int>(std::fmod(segundos, 60));
        if (h > 0) std::printf("  - A luz do Sol leva %d h %d min para chegar aqui\n", h, m);
        else       std::printf("  - A luz do Sol leva %d min %d s para chegar aqui\n", m, s);
    }

    std::printf("\n  Curiosidades:\n");
    for (const std::string& c : astro.curiosidades) std::printf("  - %s\n", c.c_str());
    std::printf("\n  (N próximo | P anterior | T sair do tour)\n");
    std::fflush(stdout);
}

void avisar(const std::string& mensagem) {
    std::printf("> %s\n", mensagem.c_str());
    std::fflush(stdout);
}
