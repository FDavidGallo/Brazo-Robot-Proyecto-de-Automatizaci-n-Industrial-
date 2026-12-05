#ifndef MOTORPP_Z_H
#define MOTORPP_Z_H

#include <Arduino.h>
#include <../Funciones/Funciones.h>
#include <../Comunicacion/Comunicacion.h>


extern int PosicionActualZ;
extern long posicionZ;
extern long EnSeteoZ;    
extern float PorcentajeZ;      
extern long totalZ;
extern bool LlegueZ; 
extern bool CONFIG_Z; 

// Final de carrera "ficticio" del eje Z (sin sensores fisicos):
// se considera que el eje llego al final de un lado si, mientras se lo manda hacia
// ese lado, el encoder no cambia al menos Z_STALL_PORC % del recorrido en Z_STALL_MS.
extern bool FinZ_Arriba;   // true = se considero que llego al tope superior
extern bool FinZ_Abajo;    // true = se considero que llego al tope inferior

#define Z_STALL_MS             2000UL  // tiempo sin movimiento para dar el final por alcanzado
#define Z_STALL_PORC           3       // cambio minimo exigido (% del recorrido totalZ)
#define Z_STALL_PULSOS_SETEO   20      // idem pero en pulsos, solo durante el seteo (aun no hay recorrido)
#define Z_RESINCRONIZAR_EN_FIN 1       // 1 = al llegar al final se corrige el encoder (0 abajo / totalZ arriba)

// Definir los pines de control de los motores y encoders
const int in1_Z = 42;  // IN3 del puente H L298N 
const int in2_Z = 43;  // IN4 del puente H L298N 

const int encoderZ_A = 20; // Pin A del encoder del eje Z
const int encoderZ_B = 21; // Pin B del encoder del eje Z

void MotorCC_Z();
void AbajoMotorZ();
void ArribaMotorZ();
void SensoresZ();      // ahora vigila el atasco del eje (final de carrera ficticio)
void readEncoderZ();
void MoverZ();
void ConfiguracionZ();
void SeteoZ();

#endif
