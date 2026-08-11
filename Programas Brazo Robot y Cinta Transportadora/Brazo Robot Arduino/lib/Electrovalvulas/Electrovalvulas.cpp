#include <Electrovalvulas.h>

bool estadoGarra = false; // Almacenar el estado de la Garra

void ConfiguracionElecG()
{
    // Configuracion para el motor
    pinMode(abrirGarra, OUTPUT);
    pinMode(cerrarGarra, OUTPUT);

    digitalWrite(abrirGarra, LOW);
    digitalWrite(cerrarGarra, HIGH);
}

void electrovalvulasGarra(){
    if (estadoGarra == true){  //Cerrar Garra
        digitalWrite(abrirGarra, HIGH);   
        digitalWrite(cerrarGarra, LOW);
    }
    else{                      //Abrir Garra
        digitalWrite(abrirGarra, LOW);  
        digitalWrite(cerrarGarra, HIGH);
    }

    delay(500);
}

