#ifndef ACTUADORES_H
#define ACTUADORES_H
#include <ESP32Servo.h>

extern const int patio, sala, cocina, bano, gradas, cuarto1, cuarto2, servomotor;
extern bool estadosLEDs[7];
extern bool estadoServo;
extern Servo myservo;

void inicializarActuadores();
void actualizarActuadores();
#endif