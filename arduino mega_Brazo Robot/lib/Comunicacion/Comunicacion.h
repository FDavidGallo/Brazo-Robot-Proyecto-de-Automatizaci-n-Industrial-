#ifndef INGRESARVALOR_H
#define INGRESARVALOR_H

#include <Arduino.h>
#include <../MotorPP_X/MotorPP_X.h>
#include <../MotorPP_Y/MotorPP_Y.h>
#include <../MotorCC_Z/MotorCC_Z.h>
#include <../MotorCC_G/MotorCC_G.h>
#include <../Funciones/Funciones.h>
#include <../Electrovalvulas/Electrovalvulas.h>

extern bool trayectorias;

void Com_Serial();
void EnviarEstado();   // POS,... y GARRA,... hacia Node-RED

#endif