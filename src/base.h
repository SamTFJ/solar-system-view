// base.h — incluído por todos os arquivos: OpenGL/GLU/GLUT do jeito certo
// em cada sistema e duas funções pequenas de apoio.
#pragma once

#ifdef __APPLE__
#include <GLUT/glut.h>   // já inclui OpenGL/gl.h e OpenGL/glu.h
#else
#include <GL/glut.h>     // freeglut: já inclui GL/gl.h e GL/glu.h
#endif

#include <algorithm>
#include <cmath>
#include <cstdlib>

// Nível de detalhe dos objetos, de 0 (poucos polígonos) a 4 (muitos),
// trocado pelas teclas [ e ]. Vale para todos: planetas, luas, Sol, rochas,
// anel e céu (Prática 04: quanto mais fatias, mais lisa a esfera).
inline int g_nivelDetalhe = 3;

// Quantas divisões usar, a partir do valor "base" do nível 3: dividido por
// 8, 4 ou 2 nos níveis 0 a 2, e dobrado no nível 4 (no mínimo 3).
inline int detalhe(int base) {
    static const float FATOR[] = {0.125f, 0.25f, 0.5f, 1.0f, 2.0f};
    return std::max(3, static_cast<int>(base * FATOR[g_nivelDetalhe]));
}

// Quantos polígonos foram desenhados no quadro atual (mostrado na tela).
inline long g_poligonos = 0;

// Número aleatório entre "minimo" e "maximo".
inline float aleatorio(float minimo, float maximo) {
    return minimo + (maximo - minimo) * static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX);
}

// Deixa o vetor com comprimento 1 (mesma direção).
inline void normalizar(float v[3]) {
    float n = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (n > 1e-6f) for (int i = 0; i < 3; ++i) v[i] /= n;
}
