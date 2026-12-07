// tempo.h — o tempo simulado e o calendário.
// O tempo é contado em dias desde J2000 (01/01/2000, 12h), a data de
// referência das tabelas da NASA. Assim os planetas ficam onde estariam
// de verdade numa data qualquer.
#pragma once

#include <string>

// Começa a simulação numa data e posiciona os astros.
void iniciarSimulacao(int dia, int mes, int ano);

// Avança o tempo (dt em segundos reais) e atualiza órbitas e rotações.
void atualizarSimulacao(float dt);

double diasSimulados();          // dias desde J2000
double diasPorSegundo();         // velocidade (negativa = tempo voltando)
void   definirDiasPorSegundo(double velocidade);
void   acelerarTempo();          // tecla +
void   desacelerarTempo();       // tecla −
void   inverterTempo();          // tecla R
void   alternarPausa();          // espaço
bool   simulacaoPausada();

// Calendário: data ↔ dias desde J2000.
double diasDesdeJ2000(int dia, int mes, int ano);
std::string dataDoDia(double diasDesdeJ2000);   // "dd/mm/aaaa"
