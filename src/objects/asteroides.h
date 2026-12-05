// asteroides.h — os objetos feitos de rocha: o cinturão de asteroides entre
// Marte e Júpiter e os asteroides que atravessam a cena.
#pragma once

#include "base.h"

// Sorteia as rochas. A textura de crateras é aplicada a todas elas.
void criarAsteroides(GLuint texturaCrateras);

// Cinturão girando devagar em volta do Sol.
void desenharCinturao(double dias);

// Asteroides que passam pela cena girando e reaparecem em outro lugar.
void atualizarAsteroides(float dt);      // dt em segundos reais (0 = pausado)
void desenharAsteroides();
void alternarAsteroides();               // tecla X
