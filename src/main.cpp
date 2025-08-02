#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <secrets.h>

const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;

WebServer server(80);

void renderWebsite(){
  server.send(200, "text/html", "<h1>Hello from ESP32!</h1> <p>This is a simple webpage.</p>");
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wifi");

  while (WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print("Retrying.....");
  }
  Serial.print("Connected!");
  Serial.print("IP of server :");
  Serial.print(WiFi.localIP());


  server.on("/", renderWebsite);

  server.begin();
  Serial.println("Client connected");

}

void loop() {
  server.handleClient();
}
