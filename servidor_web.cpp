#include "servidor_web.h"
#include "actuadores.h"
#include "sensores.h"

WebServer server(80);

void handleToggle() {
  int id = server.arg("led").toInt();
  if (id == 0) modoAutomaticoPatio = false;
  estadosLEDs[id] = !estadosLEDs[id];
  server.sendHeader("Location", "/");
  server.send(303);
}

String getHTML() {
  String html = "<html><head><meta charset='UTF-8'><style>";
  html += "body { background-color: #FFC0CB; color: black; font-family: Arial; text-align: center; }";
  html += ".container { display: flex; flex-wrap: wrap; justify-content: center; }";
  html += ".item { margin: 10px; width: 130px; padding: 10px; border: 1px solid #000; border-radius: 10px; background-color: white; }";
  html += ".btn { padding: 10px; width: 100%; cursor: pointer; border: 1px solid #000; border-radius: 10px; }";
  html += ".btn-on { background-color: #fc6998; color: white; } .btn-off { background-color: white; color: brown; }";
  html += "</style></head><body><h1>Casa</h1>";
  
  html += "<div class='container'>";
  String nombres[] = {"Patio", "Sala", "Cocina", "Baño", "Gradas", "habitación Principal", "Habitación secundaria"};
  
  for(int i=0; i<7; i++) {
    if(i == 0) continue;
    html += "<div class='item'><p>" + nombres[i] + "</p>";
    if(i == 4) {
      html += "<p><b>" + String(estadosLEDs[i] ? "Encendida" : "Apagada") + "</b></p>";
    } else {
      html += "<a href='/toggle?led=" + String(i) + "'><button class='btn " + (estadosLEDs[i] ? "btn-on" : "btn-off") + "'>" + (estadosLEDs[i] ? "Encendido" : "Agagado") + "</button></a>";
    }
    html += "</div>";
  }

  html += "<div class='item'><p>Puerta</p><p>Estado: <b>" + String(estadoServo ? "Abierta" : "Cerrada") + "</b></p>";
  html += "<a href='/toggleServo'><button class='btn " + String(estadoServo ? "btn-on" : "btn-off") + "'>Cambiar</button></a></div>";
  html += "</div><p>Luz Exterior: <span id='valor'></span></p>";

  html += "<script>";
  html += "function actualizar(){ fetch('/valor').then(r => r.text()).then(t => { document.getElementById('valor').innerHTML = (t == '1') ? 'Noche, led encendida' : 'Dia, luz apagada'; }); }";
  html += "setInterval(actualizar, 500);";
  html += "</script></body></html>";
  return html;
}

void iniciarServidor() {
  server.on("/", [](){ server.send(200, "text/html", getHTML()); });
  server.on("/toggle", handleToggle);
  server.on("/toggleServo", [](){ estadoServo = !estadoServo; server.sendHeader("Location", "/"); server.send(303); });
  server.on("/valor", [](){ server.send(200, "text/plain", (analogRead(fotoresist) < 2000 ? "1" : "0")); });
  server.begin();
}

void manejarServidor() {
  server.handleClient();
  }