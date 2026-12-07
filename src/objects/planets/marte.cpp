// marte.cpp — o planeta Marte: números, luas, textura e curiosidades.

#include "objects/planets/planetas.h"

Astro criarMarte() {
    // raio e distância (cena); órbita e rotação (dias); inclinação do eixo (graus)
    Astro marte = planeta("Marte", "marte.ppm", 0.35f, 14.5f, 686.98f, 1.026f, 25.2f);
    // excentricidade; longitude do periélio e longitude média em J2000 (graus)
    orbitaReal(marte, 0.094f, 336.04f, 355.45f);
    // diâmetro (km), distância do Sol (UA), gravidade (× a da Terra)
    dadosReais(marte, 6792.0f, 1.524f, 0.38f);
    corNoMinimapa(marte, 0.85f, 0.40f, 0.25f);
    marte.curiosidades = {
        "Tem o Monte Olimpo, o maior vulcão conhecido, com cerca de 22 km de altura.",
        "Fobos está se aproximando de Marte e um dia vai se despedaçar.",
    };
    marte.luas.push_back(lua("Fobos", 0.06f, 0.60f, 0.319f, 0.55f, 0.50f, 0.45f, 0.0f));
    marte.luas.push_back(lua("Deimos", 0.05f, 0.85f, 1.263f, 0.65f, 0.60f, 0.55f, 120.0f));
    return marte;
}
