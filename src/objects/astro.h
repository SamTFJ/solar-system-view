// astro.h — o objeto "astro" (Sol, planeta ou lua): a struct central do
// projeto, a órbita elíptica, o desenho recursivo planeta → luas e o anel.
#pragma once

#include <string>
#include <vector>
#include "base.h"

// Tudo o que um astro (Sol, planeta ou lua) precisa para ser desenhado e explicado.
struct Astro {
    std::string nome;

    // --- Escala didática (unidades da cena) ---
    // Com tamanhos reais os planetas seriam pontos invisíveis, então os raios
    // são comprimidos e as distâncias encurtadas.
    float raio      = 1.0f;
    float distancia = 0.0f;   // semieixo maior da órbita em volta do astro pai

    // --- Tempo (dias terrestres, valores reais) ---
    // Período negativo = sentido retrógrado (ex.: rotação de Vênus, órbita de Tritão).
    float periodoOrbita  = 0.0f;
    float periodoRotacao = 0.0f;

    float inclinacaoEixo = 0.0f;   // graus (Terra: 23,4; Urano: 97,8)

    // --- Órbita elíptica (leis de Kepler) ---
    float excentricidade    = 0.0f;  // 0 = círculo; Mercúrio: 0,206
    float longitudePerielio = 0.0f;  // direção do ponto mais próximo do Sol (graus)

    // --- Dados reais para o painel ---
    float gravidadeRelativa = 1.0f;  // gravidade em relação à da Terra
    float distanciaRealUA   = 0.0f;  // distância média ao Sol (unidades astronômicas)
    float diametroKm        = 0.0f;

    // --- Aparência ---
    float cor[3] = {1.0f, 1.0f, 1.0f};  // cor sem textura, ou tom aplicado sobre ela
    std::string arquivoTextura;         // caminho relativo à raiz do projeto
    bool   tingirTextura = false;       // multiplica a textura pela cor (luas sem textura própria)
    bool   emissivo      = false;       // brilha sozinho (o Sol)
    // Reflexo especular do material (Prática 04): intensidade e "brilho"
    // (GL_SHININESS, quanto maior, menor e mais concentrado o reflexo).
    float  especular     = 0.0f;
    float  brilho        = 0.0f;
    GLuint textura       = 0;           // id da textura no OpenGL (0 = sem textura)

    // Anel (Saturno): raios interno e externo, em unidades da cena.
    float raioAnelInterno = 0.0f, raioAnelExterno = 0.0f;
    std::string arquivoTexturaAnel;
    GLuint texturaAnel = 0;

    std::vector<std::string> curiosidades;
    std::vector<Astro> luas;          // giram no plano do equador do planeta

    float anguloInicial  = 0.0f;   // posição na órbita no instante zero (graus)

    // Atualizados a cada quadro a partir do tempo simulado.
    float anguloOrbita   = 0.0f;   // anomalia média: avança no mesmo ritmo o tempo todo
    float anguloRotacao  = 0.0f;
};

// Calcula os ângulos de órbita e rotação do astro (e das luas) para o
// instante "dias" do tempo simulado. Usar o tempo absoluto, em vez de somar
// um passo a cada quadro, permite pausar e voltar o tempo sem erro acumulado.
void atualizarAstro(Astro& astro, double dias);

// Carrega as texturas do astro e das luas (depois de criar a janela OpenGL).
void carregarTexturasDoAstro(Astro& astro);

// Prática 05: como a textura se combina com a cor iluminada do objeto
// (GL_MODULATE, GL_REPLACE, GL_DECAL, GL_BLEND ou GL_ADD).
void definirModoTextura(GLint modo);

// Desenha o astro e, recursivamente, as luas dele (Prática 02: pilha de matrizes).
// Deve ser chamado com a matriz posicionada no centro do astro pai.
void desenharAstro(const Astro& astro, GLUquadric* quadrica, bool mostrarOrbitas);

// Desenha o anel do astro (se ele tiver um, como Saturno).
void desenharAnel(const Astro& astro);

// --- Órbitas elípticas (leis de Kepler) ---

// Desenha a órbita (elipse) do astro em volta do pai (Prática 01: GL_LINE_LOOP).
void desenharOrbita(const Astro& astro);

// Posição do astro em relação ao pai (para planetas, o pai é o Sol, na origem).
void posicaoNoMundo(const Astro& astro, float saida[3]);

// Posição de uma lua no mundo: posição do planeta + órbita da lua, que fica
// no plano do equador (inclinado) do planeta.
void posicaoDaLuaNoMundo(const Astro& planeta, const Astro& lua, float saida[3]);
