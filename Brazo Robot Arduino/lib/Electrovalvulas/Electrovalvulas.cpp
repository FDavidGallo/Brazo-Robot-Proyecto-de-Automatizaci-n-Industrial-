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

    static bool primeraVez = true;
    static bool ultimoEstadoInformado = false;

    if (estadoGarra == true){  //Cerrar Garra
        digitalWrite(abrirGarra, HIGH);   
        digitalWrite(cerrarGarra, LOW);
    }
    else{                      //Abrir Garra
        digitalWrite(abrirGarra, LOW);  
        digitalWrite(cerrarGarra, HIGH);
    }

    // Informar por serial solo cuando el estado cambia (evita inundar el puerto)
    if (primeraVez || estadoGarra != ultimoEstadoInformado){
        Serial.println(estadoGarra ? "GARRA,CERRADA" : "GARRA,ABIERTA");
        ultimoEstadoInformado = estadoGarra;
        primeraVez = false;
    }

    delay(200); // Esperar 200 ms para evitar rebotes y permitir que la garra se mueva|
}