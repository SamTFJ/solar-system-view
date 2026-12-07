// hud.h — textos na tela, por cima da cena: nomes dos astros, painel com as
// curiosidades, linha de estado e o painel de dicas dos comandos.
#pragma once

#include "objects/astro.h"
#include <string>

// O que o painel de dicas e a linha de estado mostram.
struct EstadoDaTela {
    std::string camera;           // "Câmera livre", "Seguindo: Terra", "Tour: ..."
    std::string data;             // data simulada
    double diasPorSegundo;
    bool pausado;
    bool zBuffer, flat, curvas, orbitas, ortografica, luzDoSol, lanterna;
    const char* modoTextura;
};

// Calcula onde escrever o nome de cada astro (e das luas do astro "foco",
// -1 = nenhum). Chamar logo depois de desenhar a cena, com as matrizes dela.
void prepararNomes(int foco);

// Desenha todos os textos. "painel" é o astro cujas curiosidades aparecem
// (nullptr = nenhum); "dicas" mostra ou esconde o painel de comandos.
void desenharHud(int largura, int altura, const EstadoDaTela& estado,
                 const Astro* painel, bool dicas);
