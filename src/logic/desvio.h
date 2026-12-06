// desvio.h — faz uma curva de Bézier cúbica contornar os astros, para a
// câmera do tour não atravessar planetas, luas, anéis ou o Sol.
#pragma once

// Ajusta os pontos de controle do meio (P1 e P2) até a curva não passar por
// dentro de nenhum astro. P0 e P3 (início e fim) não mudam.
// Devolve true se precisou mexer na curva.
bool desviarDosAstros(float P[4][3]);
