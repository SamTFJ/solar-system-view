// estacao.h — a Estrela da Morte, a estação de batalha que aparece no fim do
// tour, além de Netuno. É uma homenagem a Star Wars: uma esfera
// com a textura da superfície (o prato e a trincheira vêm da imagem).
#pragma once

#include "objects/astro.h"

// Gera a textura de painéis da estação (chamar depois de criar a janela).
void criarEstacao();

// Coloca a estação além de Netuno, na direção em que Netuno está agora.
void posicionarEstacao();

void  estacaoPosicao(float saida[3]);
float estacaoRaio();

// A estação só aparece no fim do tour (surpresa).
void mostrarEstacao(bool visivel);
bool estacaoVisivel();

void desenharEstacao();

// Nome e curiosidades da estação, para o painel da tela e o terminal.
const Astro& estacaoInfo();
