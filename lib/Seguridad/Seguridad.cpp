#include <Seguridad.h>

void Config_FC(){
  pinMode(X_FC1, INPUT_PULLUP);
  pinMode(X_FC2, INPUT_PULLUP);
  pinMode(Y_FC1, INPUT);
  pinMode(Y_FC2, INPUT_PULLUP);
  pinMode(Z_FC1, INPUT_PULLUP);
  pinMode(Z_FC2, INPUT_PULLUP);
}

// Corta todos los motores. Se usa al disparar un final de carrera, porque con
// programaPausado = true MOTORES() deja de correr y los pines quedarian como estaban.
void ParadaSegura(){
  if (CONFIG_X) digitalWrite(enaX, HIGH);
  if (CONFIG_Y) digitalWrite(enaY, HIGH);
  if (CONFIG_Z) { digitalWrite(in1_Z, LOW); digitalWrite(in2_Z, LOW); }
  if (CONFIG_G) { digitalWrite(in1_G, LOW); digitalWrite(in2_G, LOW); analogWrite(PWM_G, 0); }
}

void SEGURIDAD() {

    // Tras REARME hay una ventana (REARME_GRACIA_MS) en la que no se vigilan los
    // finales de carrera para poder sacar el eje con jog. Pasada la ventana, si el
    // eje sigue sobre el final de carrera vuelve a pausar y a avisar.
    if (!programaPausado && (long)(millis() - rearmeHasta) >= 0) {

      // Eje X
      if (digitalRead(X_FC1) == HIGH || digitalRead(X_FC2) == HIGH ) {
            programaPausado = true;
            ParadaSegura();
            Serial.println("24");
            return;
      }

      // Eje Y
      if (digitalRead(Y_FC1) == LOW || digitalRead(Y_FC2) == HIGH) {
            programaPausado = true;
            ParadaSegura();
            Serial.println("25");
            return;
      }

      // Eje Z
      if (digitalRead(Z_FC1) == HIGH  || digitalRead(Z_FC2) == HIGH ) {
            programaPausado = true;
            ParadaSegura();
            Serial.println("26");
            return;
      }
    }
}
