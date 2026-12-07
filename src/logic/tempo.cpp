// tempo.cpp — tempo simulado (pausar, acelerar, inverter) e calendário.

#include "logic/tempo.h"
#include "objects/planets/planetas.h"

#include <cmath>
#include <ctime>

// Tempo simulado, em dias desde J2000 (data de referência das tabelas).
static double g_dias = 0.0;
static double g_diasPorSegundo = 2.0;
static bool   g_pausado = false;

static void atualizarAstros() {
    for (Astro& astro : g_astros)
        atualizarAstro(astro, g_dias);
}

void iniciarSimulacao(int dia, int mes, int ano) {
    g_dias = diasDesdeJ2000(dia, mes, ano);
    atualizarAstros();
}

void atualizarSimulacao(float dt) {
    if (!g_pausado) g_dias += dt * g_diasPorSegundo;
    atualizarAstros();
}

double diasSimulados()  { return g_dias; }
double diasPorSegundo() { return g_diasPorSegundo; }
void   definirDiasPorSegundo(double velocidade) { g_diasPorSegundo = velocidade; }
void   acelerarTempo()    { if (std::fabs(g_diasPorSegundo) < 2048.0) g_diasPorSegundo *= 2.0; }
void   desacelerarTempo() { if (std::fabs(g_diasPorSegundo) > 0.125) g_diasPorSegundo /= 2.0; }
void   inverterTempo()    { g_diasPorSegundo = -g_diasPorSegundo; }
void   alternarPausa()    { g_pausado = !g_pausado; }
bool   simulacaoPausada() { return g_pausado; }

// ---------------------------------------------------------------------------
// Calendário, com as funções de data da biblioteca padrão do C (<ctime>)
// ---------------------------------------------------------------------------
// Meio-dia de uma data, em segundos (time_t).
static std::time_t meioDia(int dia, int mes, int ano) {
    std::tm data = {};
    data.tm_mday = dia;
    data.tm_mon  = mes - 1;      // janeiro = 0
    data.tm_year = ano - 1900;   // anos contados a partir de 1900
    data.tm_hour = 12;
    data.tm_isdst = -1;          // horário de verão: a biblioteca decide
    return std::mktime(&data);
}

double diasDesdeJ2000(int dia, int mes, int ano) {
    return std::difftime(meioDia(dia, mes, ano), meioDia(1, 1, 2000)) / 86400.0;
}

std::string dataDoDia(double dias) {
    std::time_t instante = meioDia(1, 1, 2000) + static_cast<std::time_t>(dias * 86400.0);
    char texto[16];
    std::strftime(texto, sizeof texto, "%d/%m/%Y", std::localtime(&instante));
    return texto;
}
