#include <Arduino.h>
#include "sensores.h"
#include "actuadores.h"

const int fotoresist = 35, sensor = 13;
bool modoAutomaticoPatio = true;

void inicializarSensores() {
  pinMode(sensor, INPUT);
  }

void gestionarSensores() {
  if (modoAutomaticoPatio) estadosLEDs[0] = (analogRead(fotoresist) < 2000);
  if (digitalRead(sensor) == HIGH) {
    estadosLEDs[4] = true;
    digitalWrite(gradas, HIGH);
    delay(4000);
    estadosLEDs[4] = false;
  }
}