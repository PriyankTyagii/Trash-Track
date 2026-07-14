#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoJson.h>

#define TRIG_PIN1 5    
#define ECHO_PIN1 18   
#define TRIG_PIN2 19   
#define ECHO_PIN2 21   
#define BUZZER_PIN 4  // Define buzzer pin

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

WebServer server(80);

float binHeight = 15.0; 
unsigned long lastRequestTime = 0;
const unsigned long requestInterval = 10; // Reduce delay for real-time transmission

void setup() {
    Serial.begin(115200);
    
    pinMode(TRIG_PIN1, OUTPUT);
    pinMode(ECHO_PIN1, INPUT);
    pinMode(TRIG_PIN2, OUTPUT);
    pinMode(ECHO_PIN2, INPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, LOW); // Ensure buzzer is off initially

    WiFi.begin(ssid, password);
    Serial.print("Connecting to Wi-Fi");
    
    unsigned long startAttemptTime = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 15000) {
        Serial.print(".");
        delay(1000);
    }
    
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("\n❌ Failed to connect to Wi-Fi!");
    } else {
        Serial.println("\n✅ Connected to Wi-Fi!");
        Serial.print("📡 ESP32 IP Address: ");
        Serial.println(WiFi.localIP()); 
    }

    // Define the API route to get bin data
    server.on("/get-bin-data", HTTP_GET, sendBinData);
    
    server.begin();
    Serial.println("🌍 Web server started!");
}

void loop() {
    server.handleClient();
    
    if (millis() - lastRequestTime >= requestInterval) {
        lastRequestTime = millis();
        sendBinData();
    }
}

// Function to get distance from ultrasonic sensor
float getUltrasonicDistance(int trigPin, int echoPin) {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    long duration = pulseIn(echoPin, HIGH, 20000); 
    if (duration == 0 || duration > 30000) return binHeight; 

    float distance = duration * 0.034 / 2; 
    return distance;
}

// Function to send bin data as JSON
void sendBinData() {
    float bin1_fill = ((binHeight - getUltrasonicDistance(TRIG_PIN1, ECHO_PIN1)) / binHeight) * 100.0;
    float bin2_fill = ((binHeight - getUltrasonicDistance(TRIG_PIN2, ECHO_PIN2)) / binHeight) * 100.0;

    bin1_fill = constrain(bin1_fill, 0, 100);
    bin2_fill = constrain(bin2_fill, 0, 100);

    // Trigger buzzer if either bin is above 80%
    if (bin1_fill > 80 || bin2_fill > 80) {
        digitalWrite(BUZZER_PIN, HIGH);
    } else {
        digitalWrite(BUZZER_PIN, LOW);
    }

    StaticJsonDocument<200> jsonDoc;
    jsonDoc["bin1"] = bin1_fill;
    jsonDoc["bin2"] = bin2_fill;

    String jsonResponse;
    serializeJson(jsonDoc, jsonResponse);
    server.send(200, "application/json", jsonResponse);
    
    Serial.println("📡 Sent bin data: " + jsonResponse);
}
