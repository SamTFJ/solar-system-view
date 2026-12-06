// camera.h — câmera livre (teclado) e câmera que segue um astro.
#pragma once

enum ModoCamera {
    CAMERA_LIVRE,    // voa pela cena com W A S D + I J K L
    CAMERA_SEGUIR,   // gira em volta de um astro, acompanhando a órbita dele
    CAMERA_TOUR      // posicionada pelo tour (tour.cpp), voando pela curva de Bézier
};

struct Camera {
    ModoCamera modo = CAMERA_LIVRE;

    float olho[3]  = {0.0f, 25.0f, 60.0f};   // posição da câmera no mundo
    float alvo[3]  = {0.0f, 0.0f, 0.0f};     // para onde ela olha (calculado)

    // Modo livre: para onde a câmera aponta (graus).
    float yaw   = 0.0f;     // giro horizontal (0 = olhando para -Z)
    float pitch = -22.0f;   // giro vertical (negativo = olhando para baixo)

    // Modo seguir: qual astro, a que distância e de que ângulo.
    int   indiceAlvo   = 0;
    float distancia    = 10.0f;
    float orbitaYaw    = 0.0f;
    float orbitaPitch  = 20.0f;
};

extern Camera g_camera;

// Recalcula olho e alvo (chamar a cada quadro: o astro seguido se move).
void atualizarCamera();

// Trata uma tecla de câmera (W A S D Q E e I J K L), como as teclas que
// movem as juntas no robot.c. Devolve false se a tecla não é de câmera.
bool cameraTecla(unsigned char tecla);

// Mouse: arrastar (dx, dy em pixels) gira a câmera livre ou gira em volta
// do astro seguido; "aproximar" (> 1 afasta, < 1 aproxima) é a rodinha.
void cameraArrastar(int dx, int dy);
void cameraAproximar(float fator);

// Define a projeção da vista principal (Prática 02, cube.c): perspectiva
// (gluPerspective) ou ortográfica (glOrtho, tecla V).
void aplicarProjecao(int largura, int altura, bool ortografica);

// Chama gluLookAt com a posição atual (Prática 02). Deve vir logo depois de
// carregar a identidade na MODELVIEW e antes de desenhar a cena.
void aplicarCamera();


// Troca de modo.
void cameraSeguir(int indiceAstro);
void cameraLivre();

// Distância boa para ver o astro inteiro, com as luas mais afastadas.
float distanciaParaVer(int indiceAstro);

// Ângulo horizontal (graus) que deixa a câmera do lado iluminado do astro,
// desviada 40° para mostrar também a linha entre o dia e a noite.
float anguloLadoIluminado(int indiceAstro);

// Posição da câmera em volta de um ponto, em coordenadas esféricas.
void pontoEmVolta(const float centro[3], float yaw, float pitch, float distancia, float saida[3]);
