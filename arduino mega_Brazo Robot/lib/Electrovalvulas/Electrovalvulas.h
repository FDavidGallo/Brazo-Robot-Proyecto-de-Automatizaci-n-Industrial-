
#ifndef ELECTROVALVULAS_H
#define ELECTROVALVULAS_H

#include <Arduino.h>
#include <Comunicacion.h>

extern bool estadoGarra; // Almacenar el estado de la Garra (ultima orden)
extern bool garraAplicada; // Estado ya aplicado a los reles (true = cerrada)
const int abrirGarra = 48; // IN1 De los Reles
const int cerrarGarra = 49;  // IN2 De los Reles

void electrovalvulasGarra();
void ConfiguracionElecG();

#endif