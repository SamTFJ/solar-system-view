// musica.h — música de fundo, tocando em loop enquanto o programa roda.
//
// O OpenGL e o GLUT não têm som. Por isso a música é tocada pelo player do
// próprio sistema (afplay no macOS; ffplay, paplay ou aplay no Linux), num
// processo separado que é encerrado quando o programa fecha.
#pragma once

// Procura o arquivo de música em assets/audio/ e começa a tocar em loop.
// Se não houver arquivo, só avisa no terminal e o programa segue sem som.
void iniciarMusica();

void alternarMusica();   // tecla Tab: desliga / liga de novo
bool musicaTocando();
