#include <WiFi.h>
#include <WebServer.h>

WebServer server(80);

// Change this to name your WiFi AP
const char* ssid = "ESP32_AP";
const char* password = "12345678";

void handleGPS() {
  if (server.hasArg("lat") && server.hasArg("lon")) {
    String lat = server.arg("lat");
    String lon = server.arg("lon");

    Serial.println("✅ GPS Data Received:");
    Serial.println("---------------------------");
    Serial.println("Latitude: " + lat);
    Serial.println("Longitude: " + lon);

    Serial.println("\n🗺️ Google Maps Link:");
    Serial.println("https://www.google.com/maps?q=" + lat + "," + lon);
    Serial.println("---------------------------");

    server.send(200, "text/plain", "Location received!\nLat: " + lat + "\nLon: " + lon);
  } else {
    server.send(400, "text/plain", "Missing lat/lon parameters!");
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println("Starting ESP32 Access Point...");

  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("✅ Access Point Started!\nIP Address: ");
  Serial.println(IP);

  server.on("/gps", handleGPS);
  server.begin();

  Serial.println("\nReady to receive location data...");
  Serial.println("Connect your phone to WiFi: " + String(ssid));
  Serial.println("Then run your HTTP Shortcut!");
}

void loop() {
  server.handleClient();
}
