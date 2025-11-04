#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "Gokul";
const char* password = "sathya123";

// Replace with your Geoapify API key
const char* GEOAPIFY_API_KEY = "1ef92e5a20374ab0ba0cb4786139c40e";//====>>>PLZ dont steal😭😭🥲====>IF U COPY/PASTE THIS UR GAY

// Example coordinates (Vellore, Tamil Nadu)
float latitude  = 12.9165;
float longitude = 79.1325;

void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println("🌐 Connecting to WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ WiFi connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  getLocationFromGeoapify(latitude, longitude);
}

void loop() {
  // nothing here
}

void getLocationFromGeoapify(float lat, float lon) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = "https://api.geoapify.com/v1/geocode/reverse?lat=" 
                 + String(lat, 6) + "&lon=" + String(lon, 6)
                 + "&apiKey=" + GEOAPIFY_API_KEY;

    Serial.println("\n📡 Sending request to Geoapify:");
    Serial.println(url);

    http.begin(url);
    int httpCode = http.GET();

    if (httpCode > 0) {
      Serial.printf("HTTP Response code: %d\n", httpCode);
      String payload = http.getString();
      Serial.println("🌍 Response:\n" + payload);

      // Simple text search for key fields
      int cityPos = payload.indexOf("\"city\":\"");
      int statePos = payload.indexOf("\"state\":\"");
      int countryPos = payload.indexOf("\"country\":\"");

      if (cityPos > 0) {
        String city = payload.substring(cityPos + 8, payload.indexOf("\"", cityPos + 8));
        String state = payload.substring(statePos + 9, payload.indexOf("\"", statePos + 9));
        String country = payload.substring(countryPos + 11, payload.indexOf("\"", countryPos + 11));

        Serial.println("\n📍 Location Info:");
        Serial.println("City: " + city);
        Serial.println("State: " + state);
        Serial.println("Country: " + country);
        Serial.println("🗺️ Google Maps: https://www.google.com/maps?q=" + String(lat, 6) + "," + String(lon, 6));
      } else {
        Serial.println("⚠️ Could not parse location data.");
      }
    } else {
      Serial.printf("⚠️ HTTP Error: %s\n", http.errorToString(httpCode).c_str());
    }
    http.end();
  } else {
    Serial.println("❌ WiFi not connected!");
  }
}
