// camera.cpp — câmera livre e câmera que segue um astro.
//
// Nos dois modos o resultado final é o mesmo: um ponto "olho", um ponto
// "alvo" e o vetor "para cima", que vão para o gluLookAt (Prática 02).

#include "logic/camera.h"
#include "objects/planets/planetas.h"
#include "objects/astro.h"
#include "base.h"
#include <algorithm>
#include <cmath>

Camera g_camera;

static const float GRAUS = static_cast<float>(M_PI) / 180.0f;

// Direção para onde a câmera livre olha, a partir de yaw e pitch.
static void direcaoFrente(float saida[3]) {
    float y = g_camera.yaw * GRAUS, p = g_camera.pitch * GRAUS;
    saida[0] =  std::sin(y) * std::cos(p);
    saida[1] =  std::sin(p);
    saida[2] = -std::cos(y) * std::cos(p);
}

// Centro do astro seguido (planetas orbitam o Sol, que fica na origem).
static void centroDoAlvo(float saida[3]) {
    posicaoNoMundo(g_astros[g_camera.indiceAlvo], saida);
}

void atualizarCamera() {
    Camera& c = g_camera;
    if (c.modo == CAMERA_LIVRE) {
        float frente[3];
        direcaoFrente(frente);
        for (int i = 0; i < 3; ++i) c.alvo[i] = c.olho[i] + frente[i];
    } else if (c.modo == CAMERA_SEGUIR) {
        // Coordenadas esféricas em volta do centro do astro (que se move).
        centroDoAlvo(c.alvo);
        pontoEmVolta(c.alvo, c.orbitaYaw, c.orbitaPitch, c.distancia, c.olho);
    }
    // CAMERA_TOUR: olho e alvo são definidos pelo tour (tour.cpp).
}

bool cameraTecla(unsigned char tecla) {
    Camera& c = g_camera;
    if (c.modo == CAMERA_LIVRE) {
        float frente[3];
        direcaoFrente(frente);
        // "Direita" fica sempre na horizontal, para a câmera não rolar.
        float direita[3] = {std::cos(c.yaw * GRAUS), 0.0f, std::sin(c.yaw * GRAUS)};
        const float passo = 0.8f;   // unidades da cena por toque na tecla
        switch (tecla) {
            case 'w': for (int i = 0; i < 3; ++i) c.olho[i] += frente[i] * passo;  break;
            case 's': for (int i = 0; i < 3; ++i) c.olho[i] -= frente[i] * passo;  break;
            case 'd': for (int i = 0; i < 3; ++i) c.olho[i] += direita[i] * passo; break;
            case 'a': for (int i = 0; i < 3; ++i) c.olho[i] -= direita[i] * passo; break;
            case 'e': c.olho[1] += passo; break;
            case 'q': c.olho[1] -= passo; break;
            case 'j': c.yaw -= 3.0f; break;                               // olhar à esquerda
            case 'l': c.yaw += 3.0f; break;                               // olhar à direita
            case 'i': c.pitch = std::min(89.0f, c.pitch + 3.0f); break;   // olhar para cima
            case 'k': c.pitch = std::max(-89.0f, c.pitch - 3.0f); break;  // olhar para baixo
            default: return false;
        }
    } else if (c.modo == CAMERA_SEGUIR) {
        // W/S aproximam e afastam; A/D (ou J/L) giram em volta do astro;
        // Q/E (ou K/I) sobem e descem.
        const Astro& astro = g_astros[c.indiceAlvo];
        switch (tecla) {
            case 'w': c.distancia = std::max(astro.raio * 1.5f, c.distancia * 0.92f); break;
            case 's': c.distancia = std::min(300.0f, c.distancia * 1.08f); break;
            case 'a': case 'j': c.orbitaYaw -= 4.0f; break;
            case 'd': case 'l': c.orbitaYaw += 4.0f; break;
            case 'e': case 'i': c.orbitaPitch = std::min(85.0f, c.orbitaPitch + 3.0f); break;
            case 'q': case 'k': c.orbitaPitch = std::max(-85.0f, c.orbitaPitch - 3.0f); break;
            default: return false;
        }
    } else {
        return false;
    }
    atualizarCamera();
    return true;
}

void cameraArrastar(int dx, int dy) {
    const float graus = 0.25f;   // graus por pixel arrastado
    Camera& c = g_camera;
    if (c.modo == CAMERA_LIVRE) {
        c.yaw += dx * graus;
        c.pitch = std::clamp(c.pitch - dy * graus, -89.0f, 89.0f);
    } else if (c.modo == CAMERA_SEGUIR) {
        c.orbitaYaw -= dx * graus;
        c.orbitaPitch = std::clamp(c.orbitaPitch + dy * graus, -85.0f, 85.0f);
    } else {
        return;   // durante o voo do tour, quem guia a câmera é a curva
    }
    atualizarCamera();
}

void cameraAproximar(float fator) {
    Camera& c = g_camera;
    if (c.modo == CAMERA_SEGUIR) {
        float minimo = g_astros[c.indiceAlvo].raio * 1.5f;
        c.distancia = std::clamp(c.distancia * fator, minimo, 300.0f);
    } else if (c.modo == CAMERA_LIVRE) {
        // Câmera livre: anda para a frente ou para trás.
        float y = c.yaw * GRAUS, p = c.pitch * GRAUS;
        float frente[3] = {std::sin(y) * std::cos(p), std::sin(p), -std::cos(y) * std::cos(p)};
        float passo = (fator < 1.0f) ? 1.5f : -1.5f;
        for (int i = 0; i < 3; ++i) c.olho[i] += frente[i] * passo;
    }
    atualizarCamera();
}

void pontoEmVolta(const float centro[3], float yaw, float pitch, float distancia, float saida[3]) {
    float y = yaw * GRAUS, p = pitch * GRAUS;
    saida[0] = centro[0] + distancia * std::cos(p) * std::sin(y);
    saida[1] = centro[1] + distancia * std::sin(p);
    saida[2] = centro[2] + distancia * std::cos(p) * std::cos(y);
}

void aplicarProjecao(int largura, int altura, bool ortografica) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    double aspecto = static_cast<double>(largura) / altura;
    if (!ortografica) {
        // Perspectiva: o que está longe fica menor (campo de visão de 60°).
        gluPerspective(60.0, aspecto, 0.05, 2000.0);
    } else {
        // Ortográfica: sem perspectiva, os objetos não diminuem com a
        // distância. O tamanho da "caixa" de visão acompanha a distância da
        // câmera ao que ela está olhando, para o enquadramento ser parecido.
        double d = g_camera.modo == CAMERA_SEGUIR
                 ? g_camera.distancia
                 : std::sqrt(g_camera.olho[0] * g_camera.olho[0] + g_camera.olho[1] * g_camera.olho[1] +
                             g_camera.olho[2] * g_camera.olho[2]);
        double meia = std::max(2.0, d) * std::tan(30.0 * M_PI / 180.0);
        glOrtho(-meia * aspecto, meia * aspecto, -meia, meia, 0.05, 2000.0);
    }
    glMatrixMode(GL_MODELVIEW);
}

void aplicarCamera() {
    gluLookAt(g_camera.olho[0], g_camera.olho[1], g_camera.olho[2],
              g_camera.alvo[0], g_camera.alvo[1], g_camera.alvo[2],
              0.0, 1.0, 0.0);
}


float distanciaParaVer(int indiceAstro) {
    const Astro& astro = g_astros[indiceAstro];
    float alcance = astro.raio * 4.0f;
    for (const Astro& lua : astro.luas)
        alcance = std::max(alcance, (lua.distancia + lua.raio) * 1.8f);
    if (astro.raioAnelExterno > 0.0f)
        alcance = std::max(alcance, astro.raioAnelExterno * 2.5f);
    return alcance;
}

float anguloLadoIluminado(int indiceAstro) {
    if (indiceAstro == 0) return 30.0f;   // o Sol é iluminado de todos os lados
    float p[3];
    posicaoNoMundo(g_astros[indiceAstro], p);
    float direcaoDoSol = std::atan2(-p[0], -p[2]) / GRAUS;
    return direcaoDoSol + 40.0f;
}

void cameraSeguir(int indiceAstro) {
    g_camera.modo = CAMERA_SEGUIR;
    g_camera.indiceAlvo = indiceAstro;
    g_camera.distancia = distanciaParaVer(indiceAstro);
    g_camera.orbitaYaw   = anguloLadoIluminado(indiceAstro);
    g_camera.orbitaPitch = 15.0f;
}

void cameraLivre() {
    if (g_camera.modo == CAMERA_LIVRE) return;
    // Continua do ponto onde a câmera estava, olhando para o mesmo lugar.
    float d[3] = {g_camera.alvo[0] - g_camera.olho[0],
                  g_camera.alvo[1] - g_camera.olho[1],
                  g_camera.alvo[2] - g_camera.olho[2]};
    float horizontal = std::sqrt(d[0] * d[0] + d[2] * d[2]);
    g_camera.yaw   = std::atan2(d[0], -d[2]) / GRAUS;
    g_camera.pitch = std::atan2(d[1], horizontal) / GRAUS;
    g_camera.modo  = CAMERA_LIVRE;
}
