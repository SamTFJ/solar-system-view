// jupiter.cpp — o planeta Júpiter: números, luas, textura e curiosidades.

#include "objects/planets/planetas.h"

Astro criarJupiter() {
    // raio e distância (cena); órbita e rotação (dias); inclinação do eixo (graus)
    Astro jupiter = planeta("Júpiter", "jupiter.ppm", 1.4f, 22.0f, 4332.6f, 0.414f, 3.1f);
    // excentricidade; longitude do periélio e longitude média em J2000 (graus)
    orbitaReal(jupiter, 0.049f, 14.75f, 34.4f);
    // diâmetro (km), distância do Sol (UA), gravidade (× a da Terra)
    dadosReais(jupiter, 142984.0f, 5.203f, 2.53f);
    corNoMinimapa(jupiter, 0.85f, 0.70f, 0.55f);
    jupiter.curiosidades = {
        "A Grande Mancha Vermelha é uma tempestade maior que a Terra.",
        "Ganimedes é a maior lua do Sistema Solar, maior até que Mercúrio.",
        "Io tem vulcões ativos e Europa pode ter um oceano sob o gelo.",
    };
    jupiter.luas.push_back(lua("Io", 0.12f, 2.0f, 1.769f, 0.95f, 0.85f, 0.40f, 0.0f));
    jupiter.luas.push_back(lua("Europa", 0.11f, 2.5f, 3.551f, 0.85f, 0.80f, 0.70f, 90.0f));
    jupiter.luas.push_back(lua("Ganimedes", 0.17f, 3.1f, 7.155f, 0.60f, 0.58f, 0.55f, 180.0f));
    jupiter.luas.push_back(lua("Calisto", 0.16f, 3.8f, 16.69f, 0.45f, 0.42f, 0.38f, 270.0f));
    return jupiter;
}
