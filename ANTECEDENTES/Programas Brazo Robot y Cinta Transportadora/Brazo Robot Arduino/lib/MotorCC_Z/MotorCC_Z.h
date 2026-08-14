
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

// Definir los pines de control de los motores y encoders
const int in1_Z = 42;  // IN3 del puente H L298N 
const int in2_Z = 43;  // IN4 del puente H L298N 

const int encoderZ_A = 20; // Pin A del encoder del eje Z
const int encoderZ_B = 21; // Pin B del encoder del eje Z

// Pines para los sensores ópticos 
const int sensorOptico_Z1 = 28; // Sensor 1
const int sensorOptico_Z2 = 29; // Sensor 2

void MotorCC_Z();
void AbajoMotorZ();
void ArribaMotorZ();
void SensoresZ();
void readEncoderZ();
void MoverZ();
void ConfiguracionZ();
void SeteoZ();

#endif