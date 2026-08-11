
#ifndef MOTORPP_X_H
#define MOTORPP_X_H

#include <Arduino.h>
#include <../Funciones/Funciones.h>
#include <../Electrovalvulas/Electrovalvulas.h>

extern long posicionX;
extern volatile int PosicionActualX; // Contador de pulsos del encoder del eje X
extern long EnSeteoX;
extern float PorcentajeX;         // Almacenar valor del eje X
extern long totalX;
extern bool LlegueX;
extern bool CONFIG_X;
extern volatile int Estado_Dir;

// Definir los pines de control de los motores y encoders
const int stepPinX = 36; // Pin STEP del eje X
const int dirPinX = 38;  // Pin DIR del eje X
const int enaX = 40;     // Pin ENA del eje X


const int encoderX_A = 2; // Pin A del encoder del eje X 
const int encoderX_B = 3; // Pin B del encoder del eje X 

// Pines para los sensores ópticos 
const int sensorOptico_X1 = 25; // Sensor 1
const int sensorOptico_X2 = 24; // Sensor 2


void MotorPP_X();
void stepMotorX();
void SensoresX();
void readEncoderX();
void contarPulsosX();
void MoverX();
void ConfiguracionX();
void SeteoX();


#endif