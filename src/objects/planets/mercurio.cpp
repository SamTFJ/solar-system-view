// mercurio.cpp — o planeta Mercúrio: números, textura e curiosidades.

#include "objects/planets/planetas.h"

Astro criarMercurio() {
    // raio e distância (cena); órbita e rotação (dias); inclinação do eixo (graus)
    Astro mercurio = planeta("Mercúrio", "mercurio.ppm", 0.25f, 6.0f, 87.97f, 58.65f, 0.03f);
    // excentricidade; longitude do periélio e longitude média em J2000 (graus)
    orbitaReal(mercurio, 0.206f, 77.46f, 252.25f);
    // diâmetro (km), distância do Sol (UA), gravidade (× a da Terra)
    dadosReais(mercurio, 4879.0f, 0.387f, 0.38f);
    corNoMinimapa(mercurio, 0.60f, 0.58f, 0.55f);
    mercurio.curiosidades = {
        "Quase não tem atmosfera: a temperatura vai de cerca de -180 °C a 430 °C.",
        "Gira bem devagar: um dia em Mercúrio dura 59 dias terrestres.",
    };
    return mercurio;
}
