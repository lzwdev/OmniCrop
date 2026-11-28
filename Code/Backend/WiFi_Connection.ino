#include <WiFi.h>

const char* ssid = "FRITZ!Box 7590 ZD";
const char* password = "29211226994187585145";
WiFiServer server(80);
int tries = 0;

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    tries++;
    Serial.print(".");
    if (tries > 30) {
      Serial.println();
      Serial.println("Too many tries!");
      return;
    }
  }

  Serial.println();
  Serial.print("WiFi Connected to ");
  Serial.println(ssid);
  Serial.print("IP-Adresse: ");
  Serial.println(WiFi.localIP());
  // Webserver starten
  server.begin();
  Serial.println("Webserver started");
}

void loop() {
  WiFiClient client = server.available();
  if (client) {
    Serial.println("Client verbunden!");
    // Warten, bis eine Anfrage kommt
    while (client.connected()) {
      if (client.available()) {
        // Anfrage lesen
        String request = client.readStringUntil('\r');
        Serial.println(request);

        // HTTP-Antwort
        client.println("HTTP/1.1 200 OK");
        client.println("Content-Type: text/plain");
        client.println("Connection: close");
        client.println();

        // Deine Daten
        client.println("Arduino GIGA R1 WiFi");
        client.println("--------------------");
        client.print("WLAN: ");
        client.println(ssid);
        client.print("IP: ");
        client.println(WiFi.localIP());
        client.println("Status: Online");
        client.println("Temperatur: 24 C");

        break;
      }
    }

    delay(1);
    client.stop();

    Serial.println("Client getrennt.");
  }
}
