// venus.cpp — o planeta Vênus: números, textura e curiosidades.

#include "objects/planets/planetas.h"

Astro criarVenus() {
    // Vênus gira ao contrário: período de rotação negativo.
    // raio e distância (cena); órbita e rotação (dias); inclinação do eixo (graus)
    Astro venus = planeta("Vênus", "venus.ppm", 0.45f, 8.5f, 224.7f, -243.0f, 2.6f);
    // excentricidade; longitude do periélio e longitude média em J2000 (graus)
    orbitaReal(venus, 0.007f, 131.53f, 181.98f);
    // diâmetro (km), distância do Sol (UA), gravidade (× a da Terra)
    dadosReais(venus, 12104.0f, 0.723f, 0.91f);
    corNoMinimapa(venus, 0.90f, 0.75f, 0.45f);
    venus.curiosidades = {
        "Gira ao contrário dos outros planetas, e o dia dele é mais longo que o ano.",
        "É o planeta mais quente, por causa do efeito estufa: cerca de 465 °C.",
    };
    return venus;
}
