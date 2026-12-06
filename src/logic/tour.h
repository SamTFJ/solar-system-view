// tour.h — o tour guiado: a câmera voa por curvas de Bézier até cada astro.
#pragma once

enum EstadoTour {
    TOUR_DESLIGADO,
    TOUR_VOANDO,      // percorrendo a curva até o próximo astro (ou até a estação)
    TOUR_NO_ASTRO,    // no astro: dá uma volta em volta dele e espera N ou P
    TOUR_TEXTO,       // depois de Netuno: o texto "Em uma galáxia muito muito distante..."
    TOUR_ESTACAO      // na Estrela da Morte, o fim do tour
};

// Paradas: 0 = Sol, 1 = Mercúrio ... 8 = Netuno. A Estrela da Morte é uma
// parada especial (9), que só aparece no fim do tour.
const int TOTAL_PARADAS = 9;
const int PARADA_ESTACAO = 9;
const float DURACAO_TEXTO = 60.0f;   // segundos do texto (4 da frase + 56 do parágrafo subindo e sumindo)

void tourIniciar();      // começa pelo Sol
void tourParar();        // volta para a câmera livre
// +1 = próximo (N), -1 = anterior (P). N em Netuno começa o texto e a
// estação; N na estação volta ao Sol; N durante o texto pula direto para o voo.
void tourAvancar(int passo);

// Avança o voo, ou o giro em volta do astro (dt em segundos).
void tourAtualizar(float dt);

bool       tourAtivo();
EstadoTour tourEstado();
int        tourParada();          // astro de destino (ou atual); PARADA_ESTACAO = estação
float      tourTempoTexto();      // segundos desde o começo do texto

// Desenha a curva de Bézier do voo atual com glMap1f (Prática 06),
// junto com o polígono de controle e os 4 pontos de controle.
void tourDesenharCurva();

// Pontos de controle atuais, em coordenadas do mundo (usado pelo minimapa).
bool tourPontosDeControle(float saida[4][3]);
