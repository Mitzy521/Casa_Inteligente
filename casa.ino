#include <WiFi.h>
#include "actuadores.h"
#include "sensores.h"
#include "servidor_web.h"

const char* ssid = "Samsung ACM";
const char* password = "susanadistancia";

void setup() {
  Serial.begin(115200);
  inicializarActuadores();
  inicializarSensores();
  
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { delay(1000); Serial.print("."); }
  
  iniciarServidor();
  Serial.print("Casa conectada")
  Serial.print("IP del servidor: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  manejarServidor();
  gestionarSensores();
  actualizarActuadores();
}