#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

// WiFi Credentials
const char* ssid = "OPPO A52";        // Change to your WiFi Name
const char* password = "mariya19";    // Change to your WiFi Password

// Define sensor and actuator pins
#define FLAME_SENSOR 13   // GPIO13 - Infrared Flame Sensor
#define BUZZER 25         // GPIO25 - Buzzer
#define LED 27            // GPIO27 - Fire Alert LED
#define DHT_PIN 15        // GPIO15 - DHT11 Sensor Data Pin
#define MQ135_PIN 34      // GPIO34 - MQ135 Gas Sensor Analog Pin

// DHT11 sensor setup
#define DHTTYPE DHT11
DHT dht(DHT_PIN, DHTTYPE);

// Create Web Server on Port 80
WebServer server(80);

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(FLAME_SENSOR, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED, OUTPUT);
  pinMode(MQ135_PIN, INPUT);
  
  digitalWrite(BUZZER, LOW);
  digitalWrite(LED, LOW);

  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi!");
  Serial.print("ESP32 Web Server IP: ");
  Serial.println(WiFi.localIP());

  // Define Web Server Route
  server.on("/", handleRoot);
  server.begin();
}

// Function to Handle Web Page
void handleRoot() {
  int flame_state = digitalRead(FLAME_SENSOR);
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  int gas_level = analogRead(MQ135_PIN);

  // Create JSON response
  String json = "{";
  json += "\"flame\":\"" + String(flame_state == LOW ? "FIRE DETECTED!" : "No Fire") + "\",";
  json += "\"temperature\":\"" + String(temperature) + "°C\",";
  json += "\"humidity\":\"" + String(humidity) + "%\",";
  json += "\"gas\":\"" + String(gas_level) + "\"";
  json += "}";

  server.sendHeader("Access-Control-Allow-Origin", "*"); // Enable CORS
  server.send(200, "application/json", json);
}

void loop() {
  // Handle Web Server Requests
  server.handleClient();
}
