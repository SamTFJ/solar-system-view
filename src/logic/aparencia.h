// aparencia.h — como as superfícies aparecem: luzes, materiais (Prática 04)
// e texturas (Prática 05).
//   GL_LIGHT0: o Sol, luz posicional no centro da cena.
//   GL_LIGHT1: lanterna (spotlight) presa à câmera.
#pragma once

#include "base.h"

// Configura cores, atenuação e o cone da lanterna.
void configurarIluminacao();

// Chamar com a MODELVIEW ainda identidade, ANTES do gluLookAt: a lanterna
// fica em coordenadas da câmera e anda junto com ela (movelight.c).
void posicionarLanterna();

// Chamar DEPOIS do gluLookAt: a luz do Sol fica presa à origem do mundo.
void posicionarLuzDoSol();

void alternarLuzDoSol();    // tecla U
void alternarLanterna();    // tecla G
bool luzDoSolLigada();
bool lanternaLigada();

// Material do próximo objeto (glMaterialfv, como no light.c): cor difusa e
// ambiente (a ambiente é mais fraca, para o lado noturno ficar escuro).
void definirMaterial(float r, float g, float b);

// Reflexo especular do material: intensidade (0 = sem reflexo) e brilho
// (GL_SHININESS: quanto maior, menor e mais concentrado o reflexo).
void definirEspecular(float intensidade, float brilho);

// Carrega uma imagem PPM (assets/textures/) e cria uma textura OpenGL com
// mipmaps. "repetir" escolhe GL_REPEAT (planetas) ou GL_CLAMP (anel).
// Devolve 0 se o arquivo não puder ser lido.
GLuint carregarTextura(const char* caminho, bool repetir = true);
