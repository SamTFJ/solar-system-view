// interface.h — o que não é a cena 3D: o minimapa (segundo viewport) e os
// textos escritos no terminal.
// (O OpenGL das aulas não tem texto na tela; por isso as informações do
// tour, a ajuda e os avisos aparecem no terminal que abriu o programa.)
#pragma once

#include "objects/astro.h"
#include <string>

// Minimapa no canto inferior direito (Prática 02: glOrtho), com as órbitas,
// os planetas e a câmera; com "mostrarCurvas", também a curva do tour.
void desenharMinimapa(int largura, int altura, bool mostrarCurvas);

// Lista de teclas, mostrada ao abrir o programa.
void imprimirAjuda();

// "Painel" do tour: dados, cálculos (peso, idade, tempo da luz) e
// curiosidades do astro em que a câmera chegou.
void imprimirPainel(const Astro& astro, float pesoKg, float idadeAnos);

// Aviso curto de uma linha (ex.: "Z-buffer desligado").
void avisar(const std::string& mensagem);
