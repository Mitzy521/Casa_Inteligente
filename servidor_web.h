#ifndef SERVIDOR_WEB_H
#define SERVIDOR_WEB_H
#include <WebServer.h>

extern WebServer server;
void iniciarServidor();
void manejarServidor();
String getHTML();
#endif