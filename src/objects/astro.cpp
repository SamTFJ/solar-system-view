// astro.cpp — o objeto "astro" (Sol, planeta ou lua): atualização dos
// ângulos e desenho recursivo da esfera com as luas.
//
// Os números de cada astro ficam em objects/planets/.
//
// A hierarquia Sol → planeta → lua funciona igual ao braço robótico da
// Prática 02 (robot.c): cada nível empilha a própria transformação com
// glPushMatrix, desenha os filhos e desfaz tudo com glPopMatrix.

#include "objects/astro.h"
#include "logic/aparencia.h"
#include <cmath>

static const float PI = static_cast<float>(M_PI);
static const float GRAUS = PI / 180.0f;

static GLint g_modoTextura = GL_MODULATE;      // tecla Y
void definirModoTextura(GLint modo) { g_modoTextura = modo; }

// Converte o tempo simulado em ângulo (graus, entre 0 e 360).
// Um período negativo produz um ângulo que diminui: movimento retrógrado.
static float anguloNoTempo(double dias, float periodo) {
    if (periodo == 0.0f) return 0.0f;
    double voltas = dias / periodo;
    voltas -= std::floor(voltas);          // fica só a fração da volta atual
    return static_cast<float>(voltas * 360.0);
}

void atualizarAstro(Astro& astro, double dias) {
    astro.anguloOrbita  = std::fmod(astro.anguloInicial + anguloNoTempo(dias, astro.periodoOrbita), 360.0f);
    astro.anguloRotacao = anguloNoTempo(dias, astro.periodoRotacao);
    // Rotação sincronizada (luas): gira junto com a órbita, mostrando sempre a
    // mesma face para o planeta.
    if (astro.periodoRotacao == astro.periodoOrbita)
        astro.anguloRotacao = astro.anguloOrbita;
    for (Astro& lua : astro.luas)
        atualizarAstro(lua, dias);
}

void carregarTexturasDoAstro(Astro& astro) {
    if (!astro.arquivoTextura.empty())
        astro.textura = carregarTextura(astro.arquivoTextura.c_str(), true);
    if (!astro.arquivoTexturaAnel.empty())
        astro.texturaAnel = carregarTextura(astro.arquivoTexturaAnel.c_str(), false);
    for (Astro& lua : astro.luas)
        carregarTexturasDoAstro(lua);
}

// ---------------------------------------------------------------------------
// Desenho
// ---------------------------------------------------------------------------
static void desenharEsfera(const Astro& astro, GLUquadric* quadrica) {
    // O Sol brilha sozinho: é desenhado com a iluminação desligada, então
    // aparece com a cor da textura inteira, sem lado escuro. Os outros astros
    // são iluminados pela luz do Sol (Prática 04).
    if (astro.emissivo) glDisable(GL_LIGHTING);

    // Material (Prática 04, light.c): cor difusa/ambiente e reflexo especular,
    // o ponto brilhante onde a luz "bate e volta" na direção da câmera (nos
    // oceanos da Terra, por exemplo). Com textura, a cor base é branca (ou o
    // tom da lua), e a textura dá o desenho.
    if (astro.textura && !astro.tingirTextura) definirMaterial(1.0f, 1.0f, 1.0f);
    else                                       definirMaterial(astro.cor[0], astro.cor[1], astro.cor[2]);
    definirEspecular(astro.especular, astro.brilho);
    glColor3f(1.0f, 1.0f, 1.0f);   // usada quando a iluminação está desligada (Sol)

    if (astro.textura) {
        // Prática 05: a textura é "colada" na esfera pelo gluQuadricTexture.
        // GL_MODULATE (o padrão) multiplica a cor da textura pela cor
        // iluminada, então o lado do planeta virado para longe do Sol fica
        // escuro. A tecla Y troca o modo, como no exercício do checker.c:
        // GL_REPLACE ignora a luz, GL_DECAL, GL_BLEND e GL_ADD misturam de
        // outras formas.
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, astro.textura);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, g_modoTextura);
        gluQuadricTexture(quadrica, GL_TRUE);
    }

    // Prática 04: fatias (slices) e pilhas (stacks) definem o número de
    // faces. Elas mudam com o nível de detalhe (teclas [ e ]).
    int fatias = detalhe(48), pilhas = detalhe(32);
    gluSphere(quadrica, astro.raio, fatias, pilhas);
    g_poligonos += fatias * pilhas;

    gluQuadricTexture(quadrica, GL_FALSE);
    glDisable(GL_TEXTURE_2D);
    definirEspecular(0.0f, 0.0f);
    if (astro.emissivo) glEnable(GL_LIGHTING);
}

void desenharAstro(const Astro& astro, GLUquadric* quadrica, bool mostrarOrbitas) {
    // A órbita é desenhada no sistema de coordenadas do pai, antes de transladar.
    // Linhas não devem receber luz nem textura.
    if (mostrarOrbitas && astro.distancia > 0.0f) {
        glDisable(GL_LIGHTING);
        glColor3f(0.30f, 0.32f, 0.42f);
        desenharOrbita(astro);
        glEnable(GL_LIGHTING);
    }

    float pos[3];
    posicaoNoMundo(astro, pos);

    glPushMatrix();                                     // --- nível do astro
        // 1) Leva a origem até o ponto atual da órbita (elipse de Kepler).
        //    Só translada, sem girar: assim o eixo do planeta aponta sempre
        //    para o mesmo lado do espaço (é isso que gera as estações).
        glTranslatef(pos[0], pos[1], pos[2]);

        glPushMatrix();                                 // --- eixo inclinado
            // 2) Inclina o eixo de rotação (Urano quase deitado: 97,8°).
            glRotatef(astro.inclinacaoEixo, 0.0f, 0.0f, 1.0f);

            // As luas orbitam no plano do equador: herdam a inclinação.
            for (const Astro& lua : astro.luas)
                desenharAstro(lua, quadrica, mostrarOrbitas);

            glPushMatrix();                             // --- rotação própria
                // 3) Gira em torno do próprio eixo (Y).
                glRotatef(astro.anguloRotacao, 0.0f, 1.0f, 0.0f);
                // gluSphere desenha com os polos no eixo Z; giramos para o eixo Y.
                glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
                desenharEsfera(astro, quadrica);
            glPopMatrix();
        glPopMatrix();
    glPopMatrix();
}

// ---------------------------------------------------------------------------
// Anel (Saturno): disco furado com textura, no plano do equador
// ---------------------------------------------------------------------------
void desenharAnel(const Astro& astro) {
    if (!astro.texturaAnel) return;

    float pos[3];
    posicaoNoMundo(astro, pos);

    glPushMatrix();
    // Mesmas transformações do planeta, até o eixo inclinado: o anel fica no
    // plano do equador e não gira junto com o planeta.
    glTranslatef(pos[0], pos[1], pos[2]);
    glRotatef(astro.inclinacaoEixo, 0.0f, 0.0f, 1.0f);

    // O anel é desenhado sem iluminação: assim aparece igual por cima e
    // por baixo. Na textura (Prática 05), as falhas entre as faixas já são
    // pretas, da cor do espaço.
    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, astro.texturaAnel);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glColor3f(1.0f, 1.0f, 1.0f);

    // Disco furado feito de quadriláteros. A textura varia só ao longo do
    // raio (s). Os primeiros 30% da imagem são o anel C, quase transparente
    // na vida real: sem mistura de cores (blending, que não faz parte das
    // aulas) ele seria uma faixa escura na frente do planeta. Por isso o disco
    // começa no anel B.
    const float INICIO = 0.30f;
    float r0 = astro.raioAnelInterno + INICIO * (astro.raioAnelExterno - astro.raioAnelInterno);
    float r1 = astro.raioAnelExterno;
    const int segmentos = detalhe(128);
    g_poligonos += segmentos;
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segmentos; ++i) {
        float t = 2.0f * PI * i / segmentos;
        float c = std::cos(t), s = std::sin(t);
        glTexCoord2f(INICIO, 0.5f);
        glVertex3f(r0 * c, 0.0f, -r0 * s);
        glTexCoord2f(1.0f, 0.5f);
        glVertex3f(r1 * c, 0.0f, -r1 * s);
    }
    glEnd();

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
    glPopMatrix();
}

// ---------------------------------------------------------------------------
// Órbita elíptica (leis de Kepler)
// ---------------------------------------------------------------------------
// A "anomalia média" M cresce no mesmo ritmo o tempo todo. A equação de
// Kepler, M = E - e·sen(E), dá a "anomalia excêntrica" E, que diz onde o
// planeta está de fato na elipse. Resultado: o planeta anda mais rápido
// perto do Sol e mais devagar longe dele (2ª lei de Kepler).
static float resolverKepler(float M, float e) {
    float E = M;                                   // chute inicial
    for (int i = 0; i < 6; ++i)                    // método de Newton
        E -= (E - e * std::sin(E) - M) / (1.0f - e * std::cos(E));
    return E;
}

// Ponto da elipse para uma anomalia excêntrica E. O Sol fica num dos focos.
static void pontoDaElipse(const Astro& astro, float E, float saida[3]) {
    float a = astro.distancia, e = astro.excentricidade;
    float b = a * std::sqrt(1.0f - e * e);         // semieixo menor
    float u = a * (std::cos(E) - e);               // ao longo do eixo maior (do foco)
    float v = b * std::sin(E);                     // perpendicular a ele
    // Gira a elipse até a direção real do periélio.
    float w = astro.longitudePerielio * GRAUS;
    saida[0] =   u * std::cos(w) - v * std::sin(w);
    saida[1] =   0.0f;
    saida[2] = -(u * std::sin(w) + v * std::cos(w));
}

void posicaoNoMundo(const Astro& astro, float saida[3]) {
    float M = astro.anguloOrbita * GRAUS;   // anomalia média, em radianos
    pontoDaElipse(astro, resolverKepler(M, astro.excentricidade), saida);
}

void posicaoDaLuaNoMundo(const Astro& planeta, const Astro& lua, float saida[3]) {
    float centro[3], local[3];
    posicaoNoMundo(planeta, centro);
    posicaoNoMundo(lua, local);
    // Mesma rotação do glRotatef(inclinacaoEixo, 0, 0, 1) usado no desenho.
    float a = planeta.inclinacaoEixo * GRAUS;
    float x = local[0], y = local[1];
    local[0] = x * std::cos(a) - y * std::sin(a);
    local[1] = x * std::sin(a) + y * std::cos(a);
    for (int i = 0; i < 3; ++i) saida[i] = centro[i] + local[i];
}

void desenharOrbita(const Astro& astro) {
    const int segmentos = 256;
    glBegin(GL_LINE_LOOP);                         // Prática 01: linha fechada
    for (int i = 0; i < segmentos; ++i) {
        float p[3];
        pontoDaElipse(astro, 2.0f * PI * i / segmentos, p);
        glVertex3fv(p);
    }
    glEnd();
}
