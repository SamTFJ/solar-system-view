// netuno.cpp — o planeta Netuno: números, luas, textura e curiosidades.

#include "objects/planets/planetas.h"

Astro criarNetuno() {
    // raio e distância (cena); órbita e rotação (dias); inclinação do eixo (graus)
    Astro netuno = planeta("Netuno", "netuno.ppm", 0.78f, 45.0f, 60190.0f, 0.671f, 28.3f);
    // excentricidade; longitude do periélio e longitude média em J2000 (graus)
    orbitaReal(netuno, 0.011f, 44.97f, 304.88f);
    // diâmetro (km), distância do Sol (UA), gravidade (× a da Terra)
    dadosReais(netuno, 49528.0f, 30.07f, 1.14f);
    corNoMinimapa(netuno, 0.25f, 0.40f, 0.95f);
    netuno.curiosidades = {
        "Tem os ventos mais rápidos do Sistema Solar: mais de 2.000 km/h.",
        "Tritão orbita ao contrário, então provavelmente foi capturado.",
    };
    // Tritão: órbita retrógrada (período negativo).
    netuno.luas.push_back(lua("Tritão", 0.13f, 1.6f, -5.877f, 0.80f, 0.75f, 0.78f, 0.0f));
    return netuno;
}
