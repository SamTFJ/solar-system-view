// sol.cpp — o astro Sol: números, textura e curiosidades.

#include "objects/planets/planetas.h"

Astro criarSol() {
    // raio e distância (cena); órbita e rotação (dias); inclinação do eixo (graus)
    Astro sol = planeta("Sol", "sol.ppm", 3.0f, 0.0f, 0.0f, 25.4f, 7.25f);
    // diâmetro (km), distância do Sol (UA), gravidade (× a da Terra)
    dadosReais(sol, 1392700.0f, 0.0f, 27.9f);
    corNoMinimapa(sol, 1.00f, 0.85f, 0.30f);
    sol.emissivo = true;
    sol.curiosidades = {
        "Concentra cerca de 99,8% de toda a massa do Sistema Solar.",
        "A luz do Sol leva cerca de 8 minutos para chegar a Terra.",
    };
    return sol;
}
