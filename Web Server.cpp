#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ESP32_AP";       // ESP32 hotspot name
const char* password = "12345678";   // password (you can change)

WebServer server(80);

void handleGPS() {
  if (server.hasArg("lat") && server.hasArg("lon")) {
    String lat = server.arg("lat");
    String lon = server.arg("lon");

    Serial.println("📍 Received GPS data:");
    Serial.println("Latitude: " + lat);
    Serial.println("Longitude: " + lon);

    String response = "✅ Location received!\nLat: " + lat + "\nLon: " + lon;
    server.send(200, "text/plain", response);
  } else {
    server.send(400, "text/plain", "Missing lat/lon parameters");
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.softAP(ssid, password);

  Serial.println("📡 ESP32 Hotspot Started");
  Serial.print("➡️  Connect phone to Wi-Fi: ");
  Serial.println(ssid);
  Serial.print("📶 IP Address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/gps", handleGPS);
  server.begin();
  Serial.println("🌐 Web server running...");
}

void loop() {
  server.handleClient();
}
