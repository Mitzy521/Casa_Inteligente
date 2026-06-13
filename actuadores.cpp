#include "actuadores.h"

const int patio = 23, sala = 22, cocina = 26, bano = 25, gradas = 21, cuarto1 = 19, cuarto2 = 27, servomotor = 18;
bool estadosLEDs[7] = {0,0,0,0,0,0,0};
bool estadoServo = false;
Servo myservo;

void inicializarActuadores() {
  int pines[] = {patio, sala, cocina, bano, gradas, cuarto1, cuarto2};
  for(int p : pines) pinMode(p, OUTPUT);
  myservo.attach(servomotor);
}

void actualizarActuadores() {
  int pines[] = {patio, sala, cocina, bano, gradas, cuarto1, cuarto2};
  for(int i=0; i<7; i++) digitalWrite(pines[i], estadosLEDs[i]);
  myservo.write(estadoServo ? 90 : 0);
}