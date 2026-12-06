// abertura.cpp — o texto do fim do tour.
//
// A frase inicial usa a fonte bitmap (como os textos de hud.cpp). O
// parágrafo usa a fonte vetorial do GLUT (glutStrokeCharacter): cada letra é
// feita de linhas no espaço 3D, então pode ser inclinada para trás e
// diminuir com a distância, numa projeção em perspectiva própria
// (Prática 02). Obs.: glutStrokeCharacter não faz parte das atividades
// práticas; é uma das exceções listadas no README.
//
// O texto some ao longe escurecendo a cor (o fundo é quase preto), sem
// precisar de mistura de cores (blending).

#include "abertura.h"
#include "base.h"

#include <string>
#include <vector>

static void* const FONTE = GLUT_STROKE_ROMAN;   // letras com ~120 unidades de altura

// Texto original (só a frase de abertura é a homenagem).
static const char* TITULO = "O FIM DO TOUR";
static const char* PARAGRAFO =
    "Depois de visitar o Sol e os oito planetas, a nave do tour deixa o Sistema "
    "Solar para trás. Além de Netuno, onde a luz do Sol leva mais de quatro horas "
    "para chegar, os sensores captam um objeto estranho: a ESTRELA DA MORTE, uma "
    "estação de batalha do tamanho de uma lua. A tripulação decide se aproximar "
    "para ver de perto...";

// ---------------------------------------------------------------------------
// Fonte vetorial com acentos
// ---------------------------------------------------------------------------
// A fonte vetorial só tem as letras sem acento (ASCII). Cada letra acentuada
// vira a letra base mais o acento, desenhado à mão com algumas linhas.
enum Acento { NENHUM, AGUDO, GRAVE, CIRCUNFLEXO, TIL, CEDILHA, TREMA };
struct Letra { char base; Acento acento; };

// Lê o próximo caractere UTF-8 do texto (avançando "i") e devolve a letra base e o acento.
static Letra proximaLetra(const std::string& t, size_t& i) {
    unsigned char c = static_cast<unsigned char>(t[i++]);
    if (c < 0x80) return {static_cast<char>(c), NENHUM};
    unsigned codigo = ((c & 0x1F) << 6) | (t[i++] & 0x3F);   // acentos do português: 2 bytes
    static const struct { unsigned codigo; char base; Acento acento; } TABELA[] = {
        {0xE1, 'a', AGUDO}, {0xE0, 'a', GRAVE}, {0xE2, 'a', CIRCUNFLEXO}, {0xE3, 'a', TIL},
        {0xE9, 'e', AGUDO}, {0xEA, 'e', CIRCUNFLEXO}, {0xED, 'i', AGUDO}, {0xF3, 'o', AGUDO},
        {0xF4, 'o', CIRCUNFLEXO}, {0xF5, 'o', TIL}, {0xFA, 'u', AGUDO}, {0xFC, 'u', TREMA},
        {0xE7, 'c', CEDILHA}, {0xC1, 'A', AGUDO}, {0xC9, 'E', AGUDO}, {0xCD, 'I', AGUDO},
        {0xD3, 'O', AGUDO}, {0xDA, 'U', AGUDO}, {0xC7, 'C', CEDILHA}, {0xC3, 'A', TIL},
    };
    for (const auto& e : TABELA) if (e.codigo == codigo) return {e.base, e.acento};
    return {'?', NENHUM};
}

static float larguraLetra(char c) { return static_cast<float>(glutStrokeWidth(FONTE, c)); }

static float larguraTexto(const std::string& t) {
    float total = 0.0f;
    for (size_t i = 0; i < t.size();) total += larguraLetra(proximaLetra(t, i).base);
    return total;
}

// Desenha o acento sobre (ou sob) uma letra de largura "w", na posição atual.
static void desenharAcento(Acento a, float w, bool maiuscula) {
    float y = maiuscula ? 125.0f : 85.0f;   // altura de onde o acento começa
    glBegin(GL_LINE_STRIP);
    switch (a) {
        case AGUDO:       glVertex2f(w * 0.45f, y);        glVertex2f(w * 0.65f, y + 22); break;
        case GRAVE:       glVertex2f(w * 0.35f, y + 22);   glVertex2f(w * 0.55f, y);      break;
        case CIRCUNFLEXO: glVertex2f(w * 0.30f, y);        glVertex2f(w * 0.50f, y + 20);
                          glVertex2f(w * 0.70f, y);        break;
        case TIL:         glVertex2f(w * 0.25f, y + 4);    glVertex2f(w * 0.40f, y + 16);
                          glVertex2f(w * 0.60f, y + 6);    glVertex2f(w * 0.75f, y + 18); break;
        case CEDILHA:     glVertex2f(w * 0.50f, 0);        glVertex2f(w * 0.55f, -14);
                          glVertex2f(w * 0.40f, -28);      break;
        case TREMA:       break;
        case NENHUM:      break;
    }
    glEnd();
    if (a == TREMA) {
        glBegin(GL_LINES);
        glVertex2f(w * 0.35f, y + 8); glVertex2f(w * 0.35f, y + 14);
        glVertex2f(w * 0.65f, y + 8); glVertex2f(w * 0.65f, y + 14);
        glEnd();
    }
}

// Escreve um texto com a fonte vetorial a partir da origem atual, com
// "espacoExtra" unidades a mais em cada espaço (para justificar a linha).
static void escreverVetorial(const std::string& t, float espacoExtra) {
    glPushMatrix();
    for (size_t i = 0; i < t.size();) {
        Letra l = proximaLetra(t, i);
        if (l.acento != NENHUM) desenharAcento(l.acento, larguraLetra(l.base), l.base >= 'A' && l.base <= 'Z');
        glutStrokeCharacter(FONTE, l.base);   // desenha a letra e anda a largura dela
        if (l.base == ' ') glTranslatef(espacoExtra, 0.0f, 0.0f);
    }
    glPopMatrix();
}

// Quebra o parágrafo em linhas de no máximo "larguraMax" unidades da fonte.
static std::vector<std::string> quebrarLinhas(const std::string& texto, float larguraMax) {
    std::vector<std::string> linhas;
    std::string linha, palavra;
    for (size_t i = 0; i <= texto.size(); ++i) {
        if (i < texto.size() && texto[i] != ' ') { palavra += texto[i]; continue; }
        std::string tentativa = linha.empty() ? palavra : linha + " " + palavra;
        if (!linha.empty() && larguraTexto(tentativa) > larguraMax) { linhas.push_back(linha); linha = palavra; }
        else linha = tentativa;
        palavra.clear();
    }
    if (!linha.empty()) linhas.push_back(linha);
    return linhas;
}

// ---------------------------------------------------------------------------
// Frase inicial (fonte bitmap, centralizada)
// ---------------------------------------------------------------------------
static std::string latin1(const std::string& t) {
    std::string s;
    for (size_t i = 0; i < t.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(t[i]);
        if (c < 0x80) s += static_cast<char>(c);
        else { s += static_cast<char>(((c & 0x1F) << 6) | (t[i + 1] & 0x3F)); ++i; }
    }
    return s;
}

static void fraseInicial(int largura, int altura, float brilho) {
    std::string frase = latin1("Em uma galáxia muito muito distante...");
    void* fonte = GLUT_BITMAP_TIMES_ROMAN_24;
    int w = 0;
    for (char c : frase) w += glutBitmapWidth(fonte, static_cast<unsigned char>(c));
    glColor3f(1.0f * brilho, 0.85f * brilho, 0.25f * brilho);   // amarelo, como o parágrafo
    glRasterPos2f((largura - w) / 2.0f, altura / 2.0f);
    for (char c : frase) glutBitmapCharacter(fonte, static_cast<unsigned char>(c));
}

// ---------------------------------------------------------------------------
void desenharAbertura(int largura, int altura, float tempo) {
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();

    const float FRASE = 4.0f;   // segundos da frase inicial
    if (tempo < FRASE) {
        // Frase parada no centro, acendendo e apagando.
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluOrtho2D(0, largura, 0, altura);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        float brilho = std::min({tempo / 1.0f, 1.0f, (FRASE - tempo) / 1.0f});
        fraseInicial(largura, altura, std::max(0.0f, brilho));
    } else {
        // Parágrafo num plano deitado para trás, numa perspectiva própria.
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(45.0, static_cast<double>(largura) / altura, 0.1, 100.0);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glTranslatef(0.0f, -1.2f, -4.0f);
        glRotatef(-62.0f, 1.0f, 0.0f, 0.0f);   // deita o plano do texto para trás

        const float ESCALA = 0.0013f;         // unidades da cena por unidade da fonte
        const float LARGURA = 2.6f;           // largura da coluna de texto (unidades da cena)
        const float ENTRE_LINHAS = 0.24f;
        const float VELOCIDADE = 0.18f;       // unidades por segundo, subindo (devagar, para dar tempo de ler)
        float rolagem = -0.7f + (tempo - FRASE) * VELOCIDADE;   // o título entra logo pela base da tela

        std::vector<std::string> linhas = {TITULO, ""};
        for (const std::string& l : quebrarLinhas(PARAGRAFO, LARGURA / ESCALA)) linhas.push_back(l);

        for (size_t i = 0; i < linhas.size(); ++i) {
            float y = rolagem - i * ENTRE_LINHAS;    // posição da linha ao longo do plano
            // Some ao longe, devagar: brilho total até y = 1,2 e zero em y = 6,0.
            float brilho = std::min(1.0f, std::max(0.0f, (6.0f - y) / 4.8f));
            if (brilho <= 0.0f || linhas[i].empty()) continue;
            const std::string& texto = linhas[i];

            // Centraliza o título (que é 1,5 vez maior); justifica as linhas do
            // parágrafo (menos a última).
            float s = i == 0 ? ESCALA * 1.5f : ESCALA;
            float largura_ = larguraTexto(texto) * s, espacoExtra = 0.0f, x = -LARGURA / 2.0f;
            bool justificar = i >= 2 && i + 1 < linhas.size();
            int espacos = 0;
            for (char c : texto) espacos += c == ' ';
            if (i == 0) x = -largura_ / 2.0f;
            else if (justificar && espacos > 0) espacoExtra = (LARGURA - largura_) / espacos / ESCALA;

            glColor3f(1.0f * brilho, 0.85f * brilho, 0.25f * brilho);   // amarelo
            // "Negrito": cada linha é desenhada 3 vezes, um pouquinho deslocada.
            for (int k = 0; k < 3; ++k) {
                glPushMatrix();
                glTranslatef(x + k * 0.004f, y, 0.0f);
                glScalef(s, s, s);
                escreverVetorial(texto, espacoExtra);
                glPopMatrix();
            }
        }
    }

    // Dica discreta no canto: N pula o texto.
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, largura, 0, altura);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glColor3f(0.45f, 0.45f, 0.5f);
    std::string dica = "N  pular   |   P  voltar a Netuno";
    glRasterPos2f(largura - 250.0f, 20.0f);
    for (char c : dica) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, static_cast<unsigned char>(c));

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}
