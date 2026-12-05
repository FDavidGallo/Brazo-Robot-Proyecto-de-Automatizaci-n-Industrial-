#ifndef MOTORCC_G_H
#define MOTORCC_G_H

#include <Arduino.h>
#include <../Funciones/Funciones.h>
#include <../Comunicacion/Comunicacion.h>

extern long posicionG;
extern int PosicionActualG ;
extern float PorcentajeG;    // Almacenar valor del eje G
extern long EnSeteoG;
extern long totalG;
extern long Diferencia;
extern bool LlegueG;
extern bool CONFIG_G;
extern long minG;
extern int lectura;
extern bool logica;

const int endStop2Pin = 22; // Pin del primer final de carrera
const int endStop1Pin = 23; // Pin del segundo final de carrera
const int adcPin = 69;      // Pin ADC (A15)

// Pines para el motor
const int in1_G = 44;  // IN1 del puente H L298N 
const int in2_G = 45;  // IN2 del puente H L298N 
const int PWM_G  = 46; // Pin PWM para L298N

void ConfiguracionG();
void MotorCC_G();
void Conversor();
void SensoresG();
void MoverG();
void DerechaMotorG(int velocidad);
void IzquierdaMotorG(int velocidad);
void SeteoG();

#endif