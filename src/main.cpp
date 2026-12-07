// main.cpp — janela, callbacks do GLUT e a ordem de desenho de cada quadro.
//
// Este arquivo só JUNTA as partes do programa:
//   objects/   o que aparece na cena (astros e anéis, asteroides, fundo);
//              objects/planets/ tem um arquivo para cada planeta
//   logic/     controle (câmera, tour, desvio das curvas, tempo, luz e texturas)
//   interface  minimapa e os textos escritos no terminal
//
// Ordem de cada quadro (ver display()):
//   1. a função idle avança o tempo simulado, o tour e os asteroides;
//   2. projeção e câmera (gluPerspective/glOrtho + gluLookAt) e as luzes;
//   3. fundo, astros com anéis, cinturão e asteroides;
//   4. o minimapa, num segundo viewport.

#include "base.h"
#include "abertura.h"
#include "hud.h"
#include "interface.h"
#include "logic/aparencia.h"
#include "logic/camera.h"
#include "logic/musica.h"
#include "logic/tempo.h"
#include "logic/tour.h"
#include "objects/asteroides.h"
#include "objects/astro.h"
#include "objects/estacao.h"
#include "objects/fundo.h"
#include "objects/planets/planetas.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <string>

// ---------------------------------------------------------------------------
// Estado da janela e das opções de exibição
// ---------------------------------------------------------------------------
static int  g_largura = 1280, g_altura = 720;

static bool g_mostrarOrbitas   = true;    // tecla O
static bool g_mostrarCurvas    = false;   // tecla C: curvas de Bézier (começa desligada)
static bool g_mostrarMinimapa  = true;    // tecla H
static bool g_mostrarCinturao  = true;    // tecla B
static bool g_mostrarDicas     = true;    // tecla M: painel de dicas dos comandos

// Demonstrações das atividades práticas.
static bool g_zBuffer          = true;    // tecla Z (Prática 03: oclusão)
static bool g_sombreamentoFlat = false;   // tecla F (Prática 04: GL_FLAT × GL_SMOOTH)
static bool g_projecaoOrtografica = false;   // tecla V (Prática 02: glOrtho × gluPerspective)
static int  g_nivelTextura     = 0;       // tecla Y (Prática 05: modos de textura)
static const GLint MODOS_TEXTURA[] = {GL_MODULATE, GL_REPLACE, GL_DECAL, GL_BLEND, GL_ADD};
static const char* NOMES_TEXTURA[] = {"GL_MODULATE", "GL_REPLACE", "GL_DECAL", "GL_BLEND", "GL_ADD"};

// Usados no painel do tour ("seu peso" e "sua idade" em cada planeta).
static float g_pesoKg = 70.0f, g_idadeAnos = 20.0f;

// Tempo real: dt da animação e quadros por segundo (Prática 01, double.c).
static int  g_ultimoTempo = 0;
static int  g_quadrosNoIntervalo = 0, g_inicioIntervalo = 0;

// Mouse: botão esquerdo pressionado e última posição (para o arrasto).
static bool g_arrastando = false;
static int  g_mouseX = 0, g_mouseY = 0;

static GLUquadric* g_quadrica = nullptr;   // usada para desenhar todas as esferas


// ---------------------------------------------------------------------------
// Callbacks do GLUT
// ---------------------------------------------------------------------------
// Nome do destino atual do tour: um astro ou a Estrela da Morte.
// (A estação não está em g_astros: nunca indexar g_astros com ela.)
static std::string nomeDoDestino() {
    return tourParada() == PARADA_ESTACAO ? estacaoInfo().nome : g_astros[tourParada()].nome;
}

// Texto da linha de estado: o que a câmera está fazendo.
static std::string textoDaCamera() {
    if (tourAtivo())
        return std::string(tourEstado() == TOUR_VOANDO ? "Tour: voando até " : "Tour: ") + nomeDoDestino();
    if (g_camera.modo == CAMERA_SEGUIR) return "Seguindo: " + g_astros[g_camera.indiceAlvo].nome;
    return "Câmera livre";
}

static void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    g_poligonos = 0;   // contados de novo a cada quadro

    // --- Projeção, câmera e luzes ---
    aplicarProjecao(g_largura, g_altura, g_projecaoOrtografica);
    glLoadIdentity();
    posicionarLanterna();      // antes da câmera: anda junto com ela
    aplicarCamera();           // gluLookAt
    posicionarLuzDoSol();      // depois da câmera: fica presa ao Sol

    // Prática 03: com o z-buffer desligado, vale a ordem de desenho, e quem
    // é desenhado por último aparece na frente, mesmo estando atrás.
    if (g_zBuffer) glEnable(GL_DEPTH_TEST);
    else           glDisable(GL_DEPTH_TEST);
    glShadeModel(g_sombreamentoFlat ? GL_FLAT : GL_SMOOTH);

    // --- Cena ---
    desenharFundo(g_camera.olho);
    if (tourEstado() == TOUR_TEXTO) {
        // Fim do tour: só as estrelas e o texto, sem planetas nem textos da tela.
        desenharAbertura(g_largura, g_altura, tourTempoTexto());
        glutSwapBuffers();
        return;
    }
    for (const Astro& astro : g_astros) {
        desenharAstro(astro, g_quadrica, g_mostrarOrbitas);
        desenharAnel(astro);
    }
    desenharEstacao();   // só aparece no fim do tour
    if (g_mostrarCinturao) desenharCinturao(diasSimulados());
    desenharAsteroides();
    if (g_mostrarCurvas && tourAtivo()) tourDesenharCurva();

    // Astro em foco (do tour ou seguido pela câmera): o nome dele fica em
    // destaque, as luas recebem nome e as curiosidades aparecem no painel.
    // A estação não é um astro de g_astros: o foco dela é -1.
    int foco = -1;
    if (tourAtivo() && tourParada() < TOTAL_PARADAS) foco = tourParada();
    else if (!tourAtivo() && g_camera.modo == CAMERA_SEGUIR) foco = g_camera.indiceAlvo;
    prepararNomes(foco);   // usa as matrizes da cena, por isso vem antes do minimapa

    // --- Minimapa (segundo viewport) ---
    if (g_mostrarMinimapa) desenharMinimapa(g_largura, g_altura, g_mostrarCurvas);

    // --- Textos por cima de tudo ---
    EstadoDaTela estado = {textoDaCamera(), dataDoDia(diasSimulados()), diasPorSegundo(),
                           simulacaoPausada(), g_zBuffer, g_sombreamentoFlat, g_mostrarCurvas,
                           g_mostrarOrbitas, g_projecaoOrtografica, luzDoSolLigada(),
                           lanternaLigada(), NOMES_TEXTURA[g_nivelTextura]};
    const Astro* painel = nullptr;
    if (tourEstado() == TOUR_ESTACAO) painel = &estacaoInfo();
    else if (foco >= 0 && tourEstado() != TOUR_VOANDO) painel = &g_astros[foco];
    desenharHud(g_largura, g_altura, estado, painel, g_mostrarDicas);


    glutSwapBuffers();   // buffer duplo: a imagem só aparece pronta (Prática 01)
}

static void reshape(int largura, int altura) {
    g_largura = largura;
    g_altura  = altura > 0 ? altura : 1;
    glViewport(0, 0, g_largura, g_altura);
}

// Chamada sempre que o GLUT não tem outro evento para tratar (como o
// spinDisplay do double.c): avança a animação e pede um novo quadro.
static void idle() {
    int agora = glutGet(GLUT_ELAPSED_TIME);
    float dt = (agora - g_ultimoTempo) / 1000.0f;
    g_ultimoTempo = agora;
    if (dt > 0.1f) dt = 0.1f;   // evita saltos se a janela travar

    // Pausar congela também o tour e os asteroides.
    float dtAnimacao = simulacaoPausada() ? 0.0f : dt;
    EstadoTour antes = tourEstado();
    atualizarSimulacao(dt);
    tourAtualizar(dtAnimacao);
    atualizarAsteroides(dtAnimacao);
    atualizarCamera();

    // O tour acabou de chegar num astro: mostra o "painel" no terminal.
    if (antes == TOUR_VOANDO && tourEstado() == TOUR_NO_ASTRO)
        imprimirPainel(g_astros[tourParada()], g_pesoKg, g_idadeAnos);
    if (antes == TOUR_VOANDO && tourEstado() == TOUR_ESTACAO)
        imprimirPainel(estacaoInfo(), g_pesoKg, g_idadeAnos);

    // Prática 01: FPS (quadros por segundo), a data e a velocidade do tempo,
    // escritos no terminal a cada 10 segundos.
    ++g_quadrosNoIntervalo;
    if (agora - g_inicioIntervalo >= 10000) {
        char linha[128];
        std::snprintf(linha, sizeof linha, "%s | %g dias/s | %d FPS",
                      dataDoDia(diasSimulados()).c_str(), diasPorSegundo(),
                      g_quadrosNoIntervalo * 1000 / (agora - g_inicioIntervalo));
        avisar(linha);
        g_quadrosNoIntervalo = 0;
        g_inicioIntervalo = agora;
    }

    glutPostRedisplay();
}

// Alterna uma opção e avisa no terminal.
static void alternar(bool& opcao, const char* nome) {
    opcao = !opcao;
    avisar(std::string(nome) + (opcao ? ": ligado" : ": desligado"));
}

static void teclado(unsigned char tecla, int, int) {
    unsigned char t = static_cast<unsigned char>(std::tolower(tecla));
    if (cameraTecla(t)) return;   // W A S D Q E e I J K L

    switch (t) {
        case 27: std::exit(0);                                    // Esc
        // Tempo
        case ' ': alternarPausa(); avisar(simulacaoPausada() ? "Pausado" : "Continuando"); break;
        case '+': case '=': acelerarTempo(); break;
        case '-': case '_': desacelerarTempo(); break;
        case 'r': inverterTempo(); avisar("Tempo invertido"); break;
        // Câmera e tour
        case '9': tourParar(); cameraLivre(); avisar("Câmera livre"); break;
        case 't':
            if (tourAtivo()) { tourParar(); avisar("Tour encerrado"); }
            else             { tourIniciar(); avisar("Tour: voando até o Sol"); }
            break;
        case 'n': case 'p':
            tourAvancar(t == 'n' ? 1 : -1);
            if (tourEstado() == TOUR_TEXTO) avisar("Em uma galáxia muito muito distante... (N pula o texto)");
            else avisar("Tour: voando até " + nomeDoDestino());
            break;
        // O que aparece na tela
        case 'o': alternar(g_mostrarOrbitas, "Órbitas"); break;
        case 'c': alternar(g_mostrarCurvas, "Curvas de Bézier"); break;
        case 'h': alternar(g_mostrarMinimapa, "Minimapa"); break;
        case 'b': alternar(g_mostrarCinturao, "Cinturão de asteroides"); break;
        case 'x': alternarAsteroides(); avisar("Asteroides passando: alternado"); break;
        // Demonstrações das práticas
        case 'z': alternar(g_zBuffer, "Z-buffer (GL_DEPTH_TEST)"); break;
        case 'f': alternar(g_sombreamentoFlat, "Sombreamento GL_FLAT"); break;
        case 'v': alternar(g_projecaoOrtografica, "Projeção ortográfica (glOrtho)"); break;
        case 'u': alternarLuzDoSol(); avisar(luzDoSolLigada() ? "Luz do Sol ligada" : "Luz do Sol desligada"); break;
        case 'g': alternarLanterna(); avisar(lanternaLigada() ? "Lanterna ligada" : "Lanterna desligada"); break;
        case 'y':
            g_nivelTextura = (g_nivelTextura + 1) % 5;
            definirModoTextura(MODOS_TEXTURA[g_nivelTextura]);
            avisar(std::string("Modo de textura: ") + NOMES_TEXTURA[g_nivelTextura]);
            break;
        case '[': case ']':
            // Nível de detalhe de todos os objetos (base.h): menos ou mais polígonos.
            g_nivelDetalhe = std::clamp(g_nivelDetalhe + (t == ']' ? 1 : -1), 0, 4);
            avisar("Nível de detalhe " + std::to_string(g_nivelDetalhe) + ": esferas com " +
                   std::to_string(detalhe(48)) + " x " + std::to_string(detalhe(32)) + " fatias");
            break;
        case 'm': alternar(g_mostrarDicas, "Dicas dos comandos"); break;
        case '\t': alternarMusica(); avisar(musicaTocando() ? "Música ligada" : "Música desligada"); break;
        default:
            if (t >= '0' && t <= '8') {
                tourParar();
                cameraSeguir(t - '0');
                avisar("Seguindo: " + g_astros[t - '0'].nome);
            }
            break;
    }
}

// Mouse (glutMouseFunc, como no double.c e no movelight.c): o botão
// esquerdo começa ou termina o arrasto. A rodinha chega como os botões 3 e
// 4 no freeglut (Linux); no GLUT da Apple ela não é informada.
static void mouse(int botao, int estado, int x, int y) {
    if (botao == GLUT_LEFT_BUTTON) {
        g_arrastando = (estado == GLUT_DOWN);
        g_mouseX = x;
        g_mouseY = y;
    } else if (estado == GLUT_DOWN && (botao == 3 || botao == 4)) {
        cameraAproximar(botao == 3 ? 0.9f : 1.1f);
    }
}

// Mouse se movendo com o botão pressionado (glutMotionFunc): a diferença
// desde a última posição gira a câmera.
static void arrastarMouse(int x, int y) {
    if (!g_arrastando) return;
    cameraArrastar(x - g_mouseX, y - g_mouseY);
    g_mouseX = x;
    g_mouseY = y;
}

// ---------------------------------------------------------------------------
// Inicialização
// ---------------------------------------------------------------------------
static void inicializarOpenGL() {
    glClearColor(0.0f, 0.0f, 0.02f, 1.0f);
    glEnable(GL_DEPTH_TEST);     // Prática 03: z-buffer para a oclusão correta
    glShadeModel(GL_SMOOTH);
    g_quadrica = gluNewQuadric();
    configurarIluminacao();
}

// Cria todos os objetos da cena (depois da janela, pois usam texturas).
static void criarCena() {
    inicializarDados();
    for (Astro& astro : g_astros) carregarTexturasDoAstro(astro);
    criarFundo();
    // As rochas usam a textura da Lua (crateras), tingida com a cor de cada uma.
    criarAsteroides(g_astros[3].luas[0].textura);
    criarEstacao();
}

// Opções de linha de comando (ver README).
static void lerOpcoes(int argc, char** argv) {
    for (int i = 1; i + 1 < argc; ++i) {
        std::string opcao = argv[i];
        if (opcao == "--peso")   g_pesoKg    = static_cast<float>(std::atof(argv[i + 1]));
        if (opcao == "--idade")  g_idadeAnos = static_cast<float>(std::atof(argv[i + 1]));
        if (opcao == "--tempo")  definirDiasPorSegundo(std::atof(argv[i + 1]));
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    lerOpcoes(argc, argv);

    // GLUT_DOUBLE: buffer duplo (sem piscar); GLUT_DEPTH: pede o z-buffer.
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(g_largura, g_altura);
    glutCreateWindow("Tour pelo Sistema Solar");

    inicializarOpenGL();
    criarCena();
    // Os planetas começam onde realmente estarão no dia da apresentação.
    iniciarSimulacao(7, 12, 2026);
    imprimirAjuda();
    iniciarMusica();   // música de fundo em loop, se houver arquivo em assets/audio/

    atualizarCamera();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(teclado);
    glutMouseFunc(mouse);
    glutMotionFunc(arrastarMouse);
    glutIdleFunc(idle);

    g_ultimoTempo = g_inicioIntervalo = glutGet(GLUT_ELAPSED_TIME);
    glutMainLoop();
    return 0;
}
