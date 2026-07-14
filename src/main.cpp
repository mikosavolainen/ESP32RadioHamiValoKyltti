#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "DNA-Mokkula-E724DD";
const char* password = "36178202573";

const int pinD1 = 23; 
const int pinD2 = 22;

WebServer server(80);

void handleRoot() {
  server.send(200, "text/plain", "ESP32 Releiden ohjaus on aktiivinen. Kayta /d1/on, /d1/off, /d2/on, tai /d2/off");
}

void turnD1On() {
  digitalWrite(pinD1, LOW);
  server.send(200, "text/plain", "D1 (GPIO23) RELE on PAALLA");
}

void turnD1Off() {
  digitalWrite(pinD1, HIGH);
  server.send(200, "text/plain", "D1 (GPIO23) RELE on POIS");
}

void turnD2On() {
  digitalWrite(pinD2, LOW);
  server.send(200, "text/plain", "D2 (GPIO22) RELE on PAALLA");
}

void turnD2Off() {
  digitalWrite(pinD2, HIGH);
  server.send(200, "text/plain", "D2 (GPIO22) RELE on POIS");
}

void handleNotFound() {
  server.send(404, "text/plain", "Virhe 404: Sivua ei loydy");
}

void setup() {
  Serial.begin(115200);
  delay(10);

  digitalWrite(pinD1, HIGH);
  digitalWrite(pinD2, HIGH);
  
  pinMode(pinD1, OUTPUT);
  pinMode(pinD2, OUTPUT);

  Serial.print("Yhdistetaan verkkoon: ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi yhdistetty!");
  Serial.print("ESP32 IP-osoite on: ");
  Serial.println(WiFi.localIP());


  server.on("/", HTTP_GET, handleRoot);
  
  server.on("/d1/on", HTTP_GET, turnD1On);
  server.on("/d1/off", HTTP_GET, turnD1Off);
  
  server.on("/d2/on", HTTP_GET, turnD2On);
  server.on("/d2/off", HTTP_GET, turnD2Off);

  server.onNotFound(handleNotFound);

  server.begin();
  Serial.println("HTTP-palvelin kaynnistetty");
}

void loop() {
  server.handleClient();
}