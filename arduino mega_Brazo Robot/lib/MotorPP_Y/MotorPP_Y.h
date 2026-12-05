#ifndef MOTORPP_Y_H
#define MOTORPP_Y_H

#include <Arduino.h>
#include <../Funciones/Funciones.h>
#include <../Electrovalvulas/Electrovalvulas.h>

extern long posicionY;
extern volatile int  PosicionActualY; // Contador de pulsos del encoder del eje X
extern int EnSeteoY;
extern float PorcentajeY;         // Almacenar valor del eje Y
extern long totalY;
extern bool LlegueY;
extern bool CONFIG_Y;

// Definir los pines de control de los motores y encoders
const int stepPinY = 37; // Pin STEP del eje X
const int dirPinY = 39;  // Pin DIR del eje X
const int enaY = 41;     // Pin ENA del eje X

const int encoderY_A = 18; // Pin A del encoder del eje X
const int encoderY_B = 19; // Pin B del encoder del eje X

// Pines para los sensores ópticos 
const int sensorOptico_Y1 = 27; // Sensor 1
const int sensorOptico_Y2 = 26; // Sensor 2


void MotorPP_Y();
void stepMotorY();
void SensoresY();
void contarPulsosY();
void MoverY();
void ConfiguracionY();
void SeteoY();


#endif