// planetas.cpp — junta os astros na ordem do tour e traz as ferramentas
// usadas pelos arquivos de cada planeta: planeta(), orbitaReal(), lua()...
//
// Fonte dos dados reais: NASA Planetary Fact Sheet
// (https://nssdc.gsfc.nasa.gov/planetary/factsheet/).
// Raios e distâncias da cena estão em ESCALA DIDÁTICA: na escala real,
// com o Sol do tamanho de uma bola de futebol, Netuno ficaria a 1,5 km dele.

#include "objects/planets/planetas.h"

std::vector<Astro> g_astros;

void inicializarDados() {
    g_astros = {
        criarSol(),
        criarMercurio(),
        criarVenus(),
        criarTerra(),
        criarMarte(),
        criarJupiter(),
        criarSaturno(),
        criarUrano(),
        criarNetuno(),
    };
}

std::string caminhoTextura(const char* arquivo) {
    return std::string("assets/textures/") + arquivo;
}

Astro planeta(const char* nome, const char* arquivoTextura, float raio, float distancia,
              float periodoOrbita, float periodoRotacao, float inclinacaoEixo) {
    Astro a;
    a.nome = nome;
    a.arquivoTextura = caminhoTextura(arquivoTextura);
    a.raio = raio;
    a.distancia = distancia;
    a.periodoOrbita = periodoOrbita;
    a.periodoRotacao = periodoRotacao;
    a.inclinacaoEixo = inclinacaoEixo;
    return a;
}

void orbitaReal(Astro& a, float excentricidade, float longitudePerielio, float longitudeMediaJ2000) {
    a.excentricidade = excentricidade;
    a.longitudePerielio = longitudePerielio;
    // A equação de Kepler usa a "anomalia média", contada a partir do
    // periélio: M = longitude média − longitude do periélio.
    // Fonte: JPL, "Approximate Positions of the Planets" (ssd.jpl.nasa.gov).
    a.anguloInicial = longitudeMediaJ2000 - longitudePerielio;
}

void dadosReais(Astro& a, float diametroKm, float distanciaUA, float gravidade) {
    a.diametroKm = diametroKm;
    a.distanciaRealUA = distanciaUA;
    a.gravidadeRelativa = gravidade;
}

void corNoMinimapa(Astro& a, float r, float g, float b) {
    a.cor[0] = r; a.cor[1] = g; a.cor[2] = b;
}

Astro lua(const char* nome, float raio, float distancia, float periodo,
          float r, float g, float b, float anguloInicial) {
    // Só a Lua tem textura própria no pacote usado. As outras luas usam a
    // mesma superfície cheia de crateras, tingida com a cor delas
    // (Io amarelada, Europa clara, Titã alaranjada...).
    Astro a = planeta(nome, "lua.ppm", raio, distancia, periodo, periodo, 0.0f);
    corNoMinimapa(a, r, g, b);
    a.tingirTextura = true;
    a.anguloInicial = anguloInicial;
    return a;
}
