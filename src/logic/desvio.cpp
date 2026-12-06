// desvio.cpp — curva de Bézier que contorna os astros (Prática 06).
//
// Ideia: a curva é amostrada em vários pontos B(t). Se algum ponto cai
// dentro da "bolha" de um astro (o raio dele com uma folga), empurramos a
// curva para fora naquele ponto. Como P0 e P3 são fixos, só P1 e P2 podem
// andar. Pela fórmula
//
//   B(t) = (1-t)³·P0 + 3(1-t)²t·P1 + 3(1-t)t²·P2 + t³·P3,
//
// mover P1 de Δ1 e P2 de Δ2 move B(t) de b1·Δ1 + b2·Δ2, com
// b1 = 3(1-t)²t e b2 = 3(1-t)t². Para B(t) andar uma distância "falta" na
// direção "fora", usamos Δ1 = fora·k·b1 e Δ2 = fora·k·b2 com
// k = falta / (b1² + b2²): é o menor empurrão que resolve aquele ponto.
// Repetimos até nenhum ponto ficar dentro de um astro.

#include "logic/desvio.h"
#include "objects/planets/planetas.h"
#include "objects/estacao.h"
#include "objects/astro.h"

#include <algorithm>
#include <cmath>
#include <vector>

struct Obstaculo {
    float centro[3];
    float raio;     // raio da "bolha" que a curva não pode atravessar
};

// Todos os astros e luas, onde estão agora, com uma folga em volta.
static std::vector<Obstaculo> obstaculos() {
    std::vector<Obstaculo> lista;
    for (const Astro& astro : g_astros) {
        Obstaculo o;
        posicaoNoMundo(astro, o.centro);
        // O planeta, ou o anel, se ele for maior (Saturno), mais uma folga.
        o.raio = std::max(astro.raio * 1.4f, astro.raioAnelExterno * 1.05f) + 0.3f;
        lista.push_back(o);
        for (const Astro& lua : astro.luas) {
            Obstaculo l;
            posicaoDaLuaNoMundo(astro, lua, l.centro);
            l.raio = lua.raio * 2.0f + 0.15f;
            lista.push_back(l);
        }
    }
    if (estacaoVisivel()) {   // a estação do fim do tour também é obstáculo
        Obstaculo e;
        estacaoPosicao(e.centro);
        e.raio = estacaoRaio() * 1.3f + 0.3f;
        lista.push_back(e);
    }
    return lista;
}

static float distancia(const float a[3], const float b[3]) {
    float d[3] = {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
    return std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
}

bool desviarDosAstros(float P[4][3]) {
    // Se o início ou o fim da curva está dentro da bolha de um astro (a
    // vista de Mercúrio no periélio fica perto do Sol), a bolha daquele astro
    // encolhe só o suficiente para deixar a ponta de fora. Assim a curva
    // ainda contorna o astro, mas consegue chegar até o ponto de vista.
    std::vector<Obstaculo> lista = obstaculos();
    for (Obstaculo& o : lista) {
        float maisPerto = std::min(distancia(P[0], o.centro), distancia(P[3], o.centro));
        o.raio = std::min(o.raio, maisPerto * 0.98f);
    }

    const int AMOSTRAS = 48;
    bool mexeu = false;
    for (int tentativa = 0; tentativa < 80; ++tentativa) {
        // Procura o ponto da curva mais "afundado" dentro de algum astro.
        float pior = 0.0f, tPior = 0.0f, fora[3] = {0.0f, 1.0f, 0.0f};
        for (int k = 1; k < AMOSTRAS; ++k) {
            float t = static_cast<float>(k) / AMOSTRAS, u = 1.0f - t;
            float b[4] = {u * u * u, 3 * u * u * t, 3 * u * t * t, t * t * t};
            float B[3];
            for (int i = 0; i < 3; ++i)
                B[i] = b[0] * P[0][i] + b[1] * P[1][i] + b[2] * P[2][i] + b[3] * P[3][i];
            for (const Obstaculo& o : lista) {
                float d = distancia(B, o.centro);
                float afundou = o.raio - d;
                if (afundou > pior) {
                    pior = afundou;
                    tPior = t;
                    if (d > 1e-4f) {
                        for (int i = 0; i < 3; ++i) fora[i] = (B[i] - o.centro[i]) / d;
                    } else {
                        fora[0] = 0.0f; fora[1] = 1.0f; fora[2] = 0.0f;   // bem no centro: passa por cima
                    }
                }
            }
        }
        if (pior <= 0.0f) break;   // a curva já não atravessa nada

        // Empurra P1 e P2 para fora, na medida certa para aquele ponto sair
        // do astro (mais uma pequena margem).
        float u = 1.0f - tPior;
        float b1 = 3 * u * u * tPior, b2 = 3 * u * tPior * tPior;
        float k = (pior + 0.05f) / (b1 * b1 + b2 * b2);
        for (int i = 0; i < 3; ++i) {
            P[1][i] += fora[i] * k * b1;
            P[2][i] += fora[i] * k * b2;
        }
        mexeu = true;
    }
    return mexeu;
}
