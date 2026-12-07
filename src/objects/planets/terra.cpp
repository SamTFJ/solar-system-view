// terra.cpp — o planeta Terra: números, luas, textura e curiosidades.

#include "objects/planets/planetas.h"

Astro criarTerra() {
    // raio e distância (cena); órbita e rotação (dias); inclinação do eixo (graus)
    Astro terra = planeta("Terra", "terra.ppm", 0.5f, 11.5f, 365.26f, 0.997f, 23.4f);
    // excentricidade; longitude do periélio e longitude média em J2000 (graus)
    orbitaReal(terra, 0.017f, 102.94f, 100.46f);
    // diâmetro (km), distância do Sol (UA), gravidade (× a da Terra)
    dadosReais(terra, 12756.0f, 1.0f, 1.0f);
    corNoMinimapa(terra, 0.25f, 0.45f, 0.90f);
    terra.especular = 0.35f;      // reflexo do Sol nos oceanos
    terra.brilho = 40.0f;
    terra.curiosidades = {
        "A Lua mostra sempre a mesma face, porque gira na mesma velocidade em que orbita.",
        "O eixo inclinado em 23,4° é o que causa as estações do ano.",
    };
    terra.luas.push_back(lua("Lua", 0.14f, 1.0f, 27.32f, 0.75f, 0.75f, 0.75f, 0.0f));
    terra.luas.back().tingirTextura = false;   // a Lua tem a textura dela mesma
    return terra;
}
