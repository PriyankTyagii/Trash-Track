#include <WiFi.h>
#include <WebServer.h>

#define TRIG_PIN1 5    
#define ECHO_PIN1 18   
#define TRIG_PIN2 19   
#define ECHO_PIN2 21   

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

WebServer server(80);

float binHeight = 15.0; 

void setup() {
    Serial.begin(115200);
    
    pinMode(TRIG_PIN1, OUTPUT);
    pinMode(ECHO_PIN1, INPUT);
    pinMode(TRIG_PIN2, OUTPUT);
    pinMode(ECHO_PIN2, INPUT);

    WiFi.begin(ssid, password);
    Serial.print("Connecting to Wi-Fi");
    
    while (WiFi.status() != WL_CONNECTED) {
        Serial.print(".");
        delay(1000);
    }
    
    Serial.println("\n✅ Connected to Wi-Fi!");
    Serial.print("📡 ESP32 IP Address: ");
    Serial.println(WiFi.localIP()); 

    // Define the API route to get bin data
    server.on("/get-bin-data", HTTP_GET, sendBinData);
    
    server.begin();
    Serial.println("🌍 Web server started!");
}

void loop() {
    server.handleClient();
}

// Function to get distance from ultrasonic sensor
float getUltrasonicDistance(int trigPin, int echoPin) {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    long duration = pulseIn(echoPin, HIGH, 20000); 
    if (duration == 0) return binHeight; 

    float distance = duration * 0.034 / 2; 
    return distance;
}

// Function to send bin data as JSON
void sendBinData() {
    float bin1_fill = ((binHeight - getUltrasonicDistance(TRIG_PIN1, ECHO_PIN1)) / binHeight) * 100.0;
    float bin2_fill = ((binHeight - getUltrasonicDistance(TRIG_PIN2, ECHO_PIN2)) / binHeight) * 100.0;

    bin1_fill = constrain(bin1_fill, 0, 100);
    bin2_fill = constrain(bin2_fill, 0, 100);

    String jsonResponse = "{\"bin1\":" + String(bin1_fill) + ", \"bin2\":" + String(bin2_fill) + "}";
    
    server.send(200, "application/json", jsonResponse);
    
    Serial.println("📡 Sent bin data: " + jsonResponse);
}
