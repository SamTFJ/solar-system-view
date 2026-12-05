// fundo.h — o objeto "fundo": céu com a Via Láctea e estrelas.
#pragma once

// Sorteia as estrelas e carrega a textura da Via Láctea.
void criarFundo();

// Desenha o fundo centrado na câmera (parece infinitamente distante).
// Vem antes de tudo.
void desenharFundo(const float olhoDaCamera[3]);
