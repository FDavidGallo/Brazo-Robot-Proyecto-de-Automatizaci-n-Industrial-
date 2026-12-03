#ifndef SEGURIDAD_H
#define SEGURIDAD_H

#include <Arduino.h>
#include <Funciones.h>

// Pines de los finales de carrera
#define X_FC1 30
#define X_FC2 31
#define Y_FC1 32
#define Y_FC2 33
#define Z_FC1 34
#define Z_FC2 35


void Config_FC();
void SEGURIDAD();
void ParadaSegura();


#endif