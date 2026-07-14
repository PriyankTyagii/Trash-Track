#include <WiFi.h>
#include <HTTPClient.h>

#define TRIG_PIN1 5    // Trigger pin for Ultrasonic Sensor 1
#define ECHO_PIN1 18   // Echo pin for Ultrasonic Sensor 1
#define TRIG_PIN2 19   // Trigger pin for Ultrasonic Sensor 2
#define ECHO_PIN2 21   // Echo pin for Ultrasonic Sensor 2

#define GREEN_LED 12   // LED for bin < 50%
#define YELLOW_LED 13  // LED for bin 50-80%
#define RED_LED 14     // LED for bin > 80%

const char* ssid = "YOUR_WIFI_SSID";          // Change this to your Wi-Fi SSID
const char* password = "YOUR_WIFI_PASSWORD";  // Change this to your Wi-Fi Password
const char* serverUrl = "http://192.168.34.193:5000/get-bin-data"; // Your Node.js Server IP

float binHeight = 50.0; // Bin height in cm

void setup() {
    Serial.begin(115200);
    
    pinMode(TRIG_PIN1, OUTPUT);
    pinMode(ECHO_PIN1, INPUT);
    pinMode(TRIG_PIN2, OUTPUT);
    pinMode(ECHO_PIN2, INPUT);
    
    pinMode(GREEN_LED, OUTPUT);
    pinMode(YELLOW_LED, OUTPUT);
    pinMode(RED_LED, OUTPUT);

    // Connect to Wi-Fi
    WiFi.begin(ssid, password);
    Serial.print("Connecting to Wi-Fi");
    while (WiFi.status() != WL_CONNECTED) {
        Serial.print(".");
        delay(1000);
    }
    Serial.println("\nConnected to Wi-Fi!");
    Serial.print("ESP32 IP Address: ");
    Serial.println(WiFi.localIP());  // Print the IP Address of ESP32
}

void loop() {
    float distance1 = getUltrasonicDistance(TRIG_PIN1, ECHO_PIN1);
    float distance2 = getUltrasonicDistance(TRIG_PIN2, ECHO_PIN2);

    float bin1_fill = ((binHeight - distance1) / binHeight) * 100.0;
    float bin2_fill = ((binHeight - distance2) / binHeight) * 100.0;

    bin1_fill = constrain(bin1_fill, 0, 100);
    bin2_fill = constrain(bin2_fill, 0, 100);

    Serial.print("BIN1 Fill Level: ");
    Serial.print(bin1_fill);
    Serial.print("% | BIN2 Fill Level: ");
    Serial.print(bin2_fill);
    Serial.println("%");

    updateLEDStatus(bin1_fill, bin2_fill);
    sendDataToServer(bin1_fill, bin2_fill);

    delay(5000); // Send data every 5 seconds
}

// Function to get distance from ultrasonic sensor
float getUltrasonicDistance(int trigPin, int echoPin) {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    long duration = pulseIn(echoPin, HIGH, 20000); // Timeout added (20ms)
    if (duration == 0) return binHeight; // Return full bin if sensor fails

    float distance = duration * 0.034 / 2; // Convert to cm
    return distance;
}

// Function to update LED status based on fill levels
void updateLEDStatus(float bin1_fill, float bin2_fill) {
    float avgFill = (bin1_fill + bin2_fill) / 2.0;

    if (avgFill < 50) {
        digitalWrite(GREEN_LED, HIGH);
        digitalWrite(YELLOW_LED, LOW);
        digitalWrite(RED_LED, LOW);
    } else if (avgFill >= 50 && avgFill < 80) {
        digitalWrite(GREEN_LED, LOW);
        digitalWrite(YELLOW_LED, HIGH);
        digitalWrite(RED_LED, LOW);
    } else {
        digitalWrite(GREEN_LED, LOW);
        digitalWrite(YELLOW_LED, LOW);
        digitalWrite(RED_LED, HIGH);
    }
}

// Function to send bin fill level to server
void sendDataToServer(float bin1_fill, float bin2_fill) {
    if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;
        http.begin(serverUrl);
        http.addHeader("Content-Type", "application/json");
        http.setTimeout(5000); // Increase timeout to 5 seconds

        String payload = "{\"bin1\":" + String(bin1_fill) + ", \"bin2\":" + String(bin2_fill) + "}";
        int httpResponseCode = http.POST(payload);

        Serial.print("Server Response Code: ");
        Serial.println(httpResponseCode);

        if (httpResponseCode > 0) {
            Serial.println("✅ Data sent successfully!");
        } else {
            Serial.println("⚠️ ERROR: Could not connect to server!");
        }

        http.end();
    } else {
        Serial.println("⚠️ ERROR: Wi-Fi Disconnected! Unable to send data.");
    }
}
