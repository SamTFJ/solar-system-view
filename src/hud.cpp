// hud.cpp — textos na tela com glutBitmapCharacter, numa projeção
// ortográfica (gluOrtho2D) desenhada por cima da cena.
//
// Obs.: escrever texto na janela (glutBitmapCharacter) e converter a posição
// 3D de um planeta em pixel (gluProject) não fazem parte das atividades
// práticas; foram usados só para os nomes, o painel e as dicas.

#include "hud.h"
#include "logic/camera.h"
#include "logic/musica.h"
#include "objects/planets/planetas.h"

#include <cstdio>
#include <vector>

// ---------------------------------------------------------------------------
// Texto
// ---------------------------------------------------------------------------
// As fontes do GLUT usam Latin-1; o código está em UTF-8. Esta função
// converte os acentos (á, ç, õ...) de um para o outro.
static std::string latin1(const std::string& texto) {
    std::string saida;
    for (size_t i = 0; i < texto.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(texto[i]);
        if (c < 0x80) saida += static_cast<char>(c);
        else if ((c & 0xE0) == 0xC0 && i + 1 < texto.size()) {
            saida += static_cast<char>(((c & 0x1F) << 6) | (texto[++i] & 0x3F));
        } else {
            saida += '?';   // caractere fora do Latin-1
            while (i + 1 < texto.size() && (texto[i + 1] & 0xC0) == 0x80) ++i;
        }
    }
    return saida;
}

static void escrever(float x, float y, const std::string& texto, void* fonte = GLUT_BITMAP_HELVETICA_12) {
    glRasterPos2f(x, y);
    for (char c : latin1(texto)) glutBitmapCharacter(fonte, static_cast<unsigned char>(c));
}

static int largura(const std::string& texto, void* fonte = GLUT_BITMAP_HELVETICA_12) {
    int total = 0;
    for (char c : latin1(texto)) total += glutBitmapWidth(fonte, static_cast<unsigned char>(c));
    return total;
}

// Caixa escura com borda, atrás de um bloco de texto.
static void caixa(float x0, float y0, float x1, float y1) {
    glColor3f(0.03f, 0.04f, 0.09f);
    glRectf(x0, y0, x1, y1);
    glColor3f(0.35f, 0.42f, 0.65f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x0, y0); glVertex2f(x1, y0); glVertex2f(x1, y1); glVertex2f(x0, y1);
    glEnd();
}

// Quebra um texto em linhas de no máximo "larguraMax" pixels.
static std::vector<std::string> quebrar(const std::string& texto, int larguraMax) {
    std::vector<std::string> linhas;
    std::string linha, palavra;
    for (size_t i = 0; i <= texto.size(); ++i) {
        if (i < texto.size() && texto[i] != ' ') { palavra += texto[i]; continue; }
        std::string tentativa = linha.empty() ? palavra : linha + " " + palavra;
        if (!linha.empty() && largura(tentativa) > larguraMax) { linhas.push_back(linha); linha = palavra; }
        else linha = tentativa;
        palavra.clear();
    }
    if (!linha.empty()) linhas.push_back(linha);
    return linhas;
}

static std::string numero(double valor, int casas) {
    char texto[32];
    std::snprintf(texto, sizeof texto, "%.*f", casas, valor);
    std::string s = texto;
    for (char& c : s) if (c == '.') c = ',';
    return s;
}

// ---------------------------------------------------------------------------
// Nomes dos astros
// ---------------------------------------------------------------------------
struct Nome { float x, y; std::string texto; bool destaque; };
static std::vector<Nome> g_nomes;

void prepararNomes(int foco) {
    g_nomes.clear();
    GLdouble modelview[16], projecao[16];
    GLint viewport[4];
    glGetDoublev(GL_MODELVIEW_MATRIX, modelview);
    glGetDoublev(GL_PROJECTION_MATRIX, projecao);
    glGetIntegerv(GL_VIEWPORT, viewport);
    float frente[3] = {g_camera.alvo[0] - g_camera.olho[0], g_camera.alvo[1] - g_camera.olho[1],
                       g_camera.alvo[2] - g_camera.olho[2]};

    auto nomear = [&](const float p[3], float raio, const std::string& texto, bool destaque) {
        // Só quem está na frente da câmera.
        float v[3] = {p[0] - g_camera.olho[0], p[1] - g_camera.olho[1], p[2] - g_camera.olho[2]};
        if (v[0] * frente[0] + v[1] * frente[1] + v[2] * frente[2] <= 0.0f) return;
        // gluProject: posição 3D → pixel na tela, com as matrizes da cena.
        // Se o z-buffer já tem algo mais perto naquele pixel, o astro está
        // escondido atrás de outro e fica sem nome.
        float d = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
        GLdouble sx, sy, sz, x, y, z;
        gluProject(p[0] - v[0] / d * raio, p[1] - v[1] / d * raio, p[2] - v[2] / d * raio,
                   modelview, projecao, viewport, &sx, &sy, &sz);
        if (sx >= 0 && sy >= 0 && sx < viewport[2] && sy < viewport[3]) {
            GLfloat profundidade;
            glReadPixels(static_cast<GLint>(sx), static_cast<GLint>(sy), 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &profundidade);
            if (profundidade < sz - 1e-5) return;
        }
        if (gluProject(p[0], p[1] + raio * 1.25, p[2], modelview, projecao, viewport, &x, &y, &z) && z < 1.0)
            g_nomes.push_back({static_cast<float>(x), static_cast<float>(y) + 6.0f, texto, destaque});
    };

    for (size_t i = 0; i < g_astros.size(); ++i) {
        float p[3];
        posicaoNoMundo(g_astros[i], p);
        nomear(p, g_astros[i].raio, g_astros[i].nome, static_cast<int>(i) == foco);
        if (static_cast<int>(i) != foco) continue;
        for (const Astro& lua : g_astros[i].luas) {   // luas só do astro em foco
            posicaoDaLuaNoMundo(g_astros[i], lua, p);
            nomear(p, lua.raio, lua.nome, false);
        }
    }
}

static void desenharNomes() {
    for (const Nome& n : g_nomes) {
        void* fonte = n.destaque ? GLUT_BITMAP_HELVETICA_18 : GLUT_BITMAP_HELVETICA_12;
        float x = n.x - largura(n.texto, fonte) / 2.0f;
        glColor3f(0.0f, 0.0f, 0.0f);
        escrever(x + 1, n.y - 1, n.texto, fonte);   // sombra, para ler sobre planetas claros
        if (n.destaque) glColor3f(1.0f, 0.85f, 0.4f); else glColor3f(0.75f, 0.85f, 1.0f);
        escrever(x, n.y, n.texto, fonte);
    }
}

// ---------------------------------------------------------------------------
// Painel com os dados e as curiosidades do astro
// ---------------------------------------------------------------------------
static void desenharPainel(const Astro& a, int larguraTela, int alturaTela) {
    const int L = 380, margem = 14;
    std::vector<std::pair<std::string, int>> linhas;   // texto e tipo (0 dado, 1 título, 2 curiosidade)
    if (a.diametroKm > 0.0f) linhas.push_back({"Diâmetro: " + numero(a.diametroKm, 0) + " km", 0});
    if (a.distancia > 0.0f) {
        linhas.push_back({"Distância do Sol: " + numero(a.distanciaRealUA, 2) + " UA", 0});
        linhas.push_back({"Ano: " + numero(std::fabs(a.periodoOrbita) / 365.256, 2) + " anos terrestres", 0});
    }
    if (a.gravidadeRelativa > 0.0f)
        linhas.push_back({"Gravidade: " + numero(a.gravidadeRelativa, 2) + " × a da Terra", 0});
    linhas.push_back({"Curiosidades", 1});
    for (const std::string& c : a.curiosidades)
        for (const std::string& l : quebrar("- " + c, L - 2 * margem)) linhas.push_back({l, 2});

    float x0 = larguraTela - L - 16.0f, y1 = alturaTela - 16.0f;
    float y0 = y1 - 48.0f - 17.0f * linhas.size();
    caixa(x0, y0, x0 + L, y1);
    glColor3f(1.0f, 0.88f, 0.55f);
    escrever(x0 + margem, y1 - 30, a.nome, GLUT_BITMAP_TIMES_ROMAN_24);
    float y = y1 - 52;
    for (const auto& [texto, tipo] : linhas) {
        if (tipo == 1) glColor3f(0.55f, 0.75f, 1.0f);
        else if (tipo == 2) glColor3f(1.0f, 1.0f, 0.9f);
        else glColor3f(0.82f, 0.85f, 0.92f);
        escrever(x0 + margem, y, texto);
        y -= 17.0f;
    }
}

// ---------------------------------------------------------------------------
// Painel de dicas dos comandos (com o estado de cada opção)
// ---------------------------------------------------------------------------
static void desenharDicas(const EstadoDaTela& e) {
    auto ligado = [](bool b) { return std::string(b ? "ligado" : "desligado"); };
    int fatias = detalhe(48), pilhas = detalhe(32);
    // Cada linha: tecla, descrição e estado (estado vazio = só a dica).
    struct Linha { const char* tecla; std::string texto, estado; };
    std::vector<Linha> linhas = {
        {"W A S D", "mover a câmera  (Q E: descer / subir)", ""},
        {"I J K L", "olhar / girar em volta (ou arrastar o mouse)", ""},
        {"1 a 8, 0", "seguir planeta, Sol  (9: câmera livre)", ""},
        {"T  N  P", "tour: começar/sair, próximo, anterior", ""},
        {"Espaço + -", "pausar, acelerar, desacelerar (R: voltar)", ""},
        {"", "", ""},
        {"F", "sombreamento", e.flat ? "GL_FLAT" : "GL_SMOOTH"},
        {"Z", "z-buffer", ligado(e.zBuffer)},
        {"C", "curva de Bézier do tour", ligado(e.curvas)},
        {"[  ]", "polígonos (nível " + std::to_string(g_nivelDetalhe) + ")",
         std::to_string(fatias) + " x " + std::to_string(pilhas) + " por esfera"},
        {"V", "projeção", e.ortografica ? "ortográfica" : "perspectiva"},
        {"U  G", "luz do Sol / lanterna", ligado(e.luzDoSol) + " / " + ligado(e.lanterna)},
        {"Y", "modo de textura", e.modoTextura},
        {"O B X H", "órbitas, cinturão, asteroides, minimapa", ""},
        {"Tab", "música de fundo", ligado(musicaTocando())},
        {"M", "esconder estas dicas", ""},
    };
    const float L = 470, alturaLinha = 16, x0 = 16, y0 = 16;
    float y1 = y0 + 24 + alturaLinha * linhas.size();
    caixa(x0, y0, x0 + L, y1);
    glColor3f(0.55f, 0.75f, 1.0f);
    escrever(x0 + 10, y1 - 18, "Comandos", GLUT_BITMAP_HELVETICA_18);
    float y = y1 - 38;
    for (const Linha& l : linhas) {
        glColor3f(1.0f, 0.85f, 0.4f);
        escrever(x0 + 10, y, l.tecla);
        glColor3f(0.85f, 0.88f, 0.95f);
        escrever(x0 + 90, y, l.texto);
        if (!l.estado.empty()) {
            glColor3f(0.55f, 1.0f, 0.65f);
            escrever(x0 + L - 10 - largura(l.estado), y, l.estado);
        }
        y -= alturaLinha;
    }
}

// ---------------------------------------------------------------------------
void desenharHud(int larguraTela, int alturaTela, const EstadoDaTela& e,
                 const Astro* painel, bool dicas) {
    // Projeção ortográfica em pixels, por cima da cena.
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, larguraTela, 0, alturaTela);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);

    desenharNomes();

    // Linha de estado, no alto à esquerda.
    glColor3f(1.0f, 1.0f, 1.0f);
    escrever(14, alturaTela - 24, e.camera, GLUT_BITMAP_HELVETICA_18);
    std::string tempo = e.data + "   |   " + numero(e.diasPorSegundo, 2) + " dias/s   |   " +
                        std::to_string(g_poligonos) + " polígonos" + (e.pausado ? "   |   PAUSADO" : "");
    escrever(14, alturaTela - 44, tempo);

    if (painel) desenharPainel(*painel, larguraTela, alturaTela);
    if (dicas) desenharDicas(e);
    else { glColor3f(1.0f, 0.85f, 0.4f); escrever(16, 16, "M  mostrar os comandos"); }

    glEnable(GL_LIGHTING);
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}
