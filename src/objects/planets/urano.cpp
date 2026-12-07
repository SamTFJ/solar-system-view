// urano.cpp — o planeta Urano: números, luas, textura e curiosidades.

#include "objects/planets/planetas.h"

Astro criarUrano() {
    // Urano: inclinação maior que 90° faz o planeta girar "deitado" e ao contrário.
    // raio e distância (cena); órbita e rotação (dias); inclinação do eixo (graus)
    Astro urano = planeta("Urano", "urano.ppm", 0.8f, 38.0f, 30687.0f, 0.718f, 97.8f);
    // excentricidade; longitude do periélio e longitude média em J2000 (graus)
    orbitaReal(urano, 0.046f, 170.96f, 313.23f);
    // diâmetro (km), distância do Sol (UA), gravidade (× a da Terra)
    dadosReais(urano, 51118.0f, 19.19f, 0.89f);
    corNoMinimapa(urano, 0.55f, 0.85f, 0.90f);
    urano.curiosidades = {
        "Gira \"deitado\": o eixo é inclinado cerca de 98°.",
        "Cada polo passa 42 anos seguidos de dia e 42 anos de noite.",
    };
    urano.luas.push_back(lua("Miranda", 0.07f, 1.3f, 1.413f, 0.70f, 0.70f, 0.72f, 0.0f));
    urano.luas.push_back(lua("Titânia", 0.10f, 1.8f, 8.706f, 0.65f, 0.62f, 0.60f, 120.0f));
    urano.luas.push_back(lua("Oberon", 0.10f, 2.2f, 13.46f, 0.60f, 0.55f, 0.52f, 240.0f));
    return urano;
}
