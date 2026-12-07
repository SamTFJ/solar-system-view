// planetas.h — os astros do Sistema Solar (um arquivo .cpp para cada um).
// Cada função devolve o astro pronto: números reais, escala didática,
// textura, luas e curiosidades.
#pragma once

#include "objects/astro.h"
#include <string>
#include <vector>

Astro criarSol();   // Sol
Astro criarMercurio();   // Mercúrio
Astro criarVenus();   // Vênus
Astro criarTerra();   // Terra
Astro criarMarte();   // Marte
Astro criarJupiter();   // Júpiter
Astro criarSaturno();   // Saturno
Astro criarUrano();   // Urano
Astro criarNetuno();   // Netuno

// Os astros, na ordem das paradas do tour: 0 = Sol, 1 = Mercúrio ... 8 = Netuno.
extern std::vector<Astro> g_astros;

// Monta a lista (chamar uma vez, no início do programa).
void inicializarDados();

// --- Ferramentas para montar um astro (usadas pelos arquivos de cada um) ---

// Cria um astro com textura (arquivo de assets/textures/) e os números da
// cena: raio e distância em escala didática; períodos de órbita e de rotação
// em dias terrestres (negativo = ao contrário); inclinação do eixo em graus.
Astro planeta(const char* nome, const char* arquivoTextura, float raio, float distancia,
              float periodoOrbita, float periodoRotacao, float inclinacaoEixo);

// Órbita real (tabela do JPL): excentricidade, longitude do periélio e
// longitude média em J2000 (graus). Daí sai onde o planeta está numa data.
void orbitaReal(Astro& a, float excentricidade, float longitudePerielio, float longitudeMediaJ2000);

// Números reais mostrados no painel do tour.
void dadosReais(Astro& a, float diametroKm, float distanciaUA, float gravidade);

// Cor do hexágono do astro no minimapa.
void corNoMinimapa(Astro& a, float r, float g, float b);

// Lua com rotação sincronizada (mostra sempre a mesma face para o planeta),
// textura da Lua tingida com a cor (r, g, b) e posição inicial na órbita (graus).
Astro lua(const char* nome, float raio, float distancia, float periodo,
          float r, float g, float b, float anguloInicial);

// Caminho completo de um arquivo da pasta assets/textures/.
std::string caminhoTextura(const char* arquivo);
