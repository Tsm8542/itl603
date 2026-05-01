#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <SoftwareSerial.h>

// WiFi
const char* ssid = "PLLIT";
const char* password = "0225490959";

// Backend
const char* serverUrl = "https://smartpos-15k9.onrender.com/api/scan";

// Serial link Arduino → NodeMCU
SoftwareSerial mySerial(D5, D6);  // RX, TX

String scannedUID = "";

void setup() {
  Serial.begin(115200);
  mySerial.begin(9600);

  Serial.println("\n======================");
  Serial.println("NODEMCU STARTING...");
  Serial.println("======================");

  WiFi.begin(ssid, password);

  Serial.print("Connecting WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  Serial.println("Waiting for Arduino data...");
}

void loop() {

  // 🔥 DEBUG: always show loop is running
  static unsigned long lastCheck = 0;
  if (millis() - lastCheck > 3000) {
    Serial.println("NodeMCU alive, waiting for serial...");
    lastCheck = millis();
  }

  // 🔥 READ FROM ARDUINO
  if (mySerial.available()) {

    Serial.println(">>> Serial data detected!");

    scannedUID = mySerial.readStringUntil('\n');
    scannedUID.trim();

    Serial.print("RAW UID RECEIVED: ");
    Serial.println(scannedUID);

    if (scannedUID.length() > 0) {

      Serial.println("Valid UID detected → sending to server");

      sendToServer(scannedUID, 1);  // quantity fixed = 1
    } else {
      Serial.println("Empty UID ignored");
    }
  }
}

void sendToServer(String uid, int quantity) {

  Serial.println("Preparing API request...");

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected!");
    return;
  }

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;

  // 🔥 STRICT JSON FORMAT (VERY IMPORTANT FOR FASTAPI)
  String payload = "{";
  payload += "\"uid\":\"" + uid + "\",";
  payload += "\"quantity\":" + String(quantity);
  payload += "}";

  Serial.println("FINAL PAYLOAD:");
  Serial.println(payload);

  http.begin(client, serverUrl);

  http.addHeader("Content-Type", "application/json");
  http.addHeader("Accept", "application/json");

  int code = http.POST(payload);

  Serial.print("HTTP RESPONSE CODE: ");
  Serial.println(code);

  if (code > 0) {

    String response = http.getString();

    Serial.println("SERVER RESPONSE:");
    Serial.println(response);

    if (code == 200) {
      Serial.println("SUCCESS → Data stored in DB");
    } else {
      Serial.println("Server rejected request");
    }

  } else {
    Serial.print("HTTP FAILED: ");
    Serial.println(http.errorToString(code));
  }

  http.end();
}