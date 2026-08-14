#include <Seguridad.h>

void Config_FC(){
  pinMode(X_FC1, INPUT_PULLUP);
  pinMode(X_FC2, INPUT_PULLUP);
  pinMode(Y_FC1, INPUT);
  pinMode(Y_FC2, INPUT_PULLUP);
  pinMode(Z_FC1, INPUT_PULLUP);
  pinMode(Z_FC2, INPUT_PULLUP);
}

void SEGURIDAD() {

    if (!programaPausado) {

      // Eje X
      if (digitalRead(X_FC1) == HIGH || digitalRead(X_FC2) == HIGH ) {
          //  programaPausado = true;
           Serial.println("24");
            return;
      }

      // Eje Y
      if (digitalRead(Y_FC1) == LOW || digitalRead(Y_FC2) == HIGH) {
          //  programaPausado = true;
            Serial.println("25");
            return;
      }

      // Eje Z
      if (digitalRead(Z_FC1) == HIGH  || digitalRead(Z_FC2) == HIGH ) {
          //  programaPausado = true;
            Serial.println("26");
            return;
      }
    }
}
