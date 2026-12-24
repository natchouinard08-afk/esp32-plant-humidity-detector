#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

const char* WIFI_SSID = "wifi name";
const char* WIFI_PASS = "password";
const char* NTFY_URL  = "https://ntfy.sh/your-secret-topic-name";

const int SENSOR_DO_PIN = 25;
const int LED_PIN       = 26;

const unsigned long BLINK_INTERVAL = 500;                  // ms
const unsigned long REMINDER_INTERVAL = 6UL * 60 * 60 * 1000; // 6 hours

unsigned long lastBlink = 0;
unsigned long lastNotification = 0;
bool ledState = false;
bool notified = false;

void connectWiFi() {
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
}

bool sendNotification(const char* message) {
  if (WiFi.status() != WL_CONNECTED) connectWiFi();

  WiFiClientSecure client;
  client.setInsecure(); // skips certificate check: fine for learning

  HTTPClient http;
  http.begin(client, NTFY_URL);
  http.addHeader("Title", "Plant alert");
  int code = http.POST(message);
  http.end();

  Serial.printf("Notification response: %d\n", code);
  return code == 200;
}

void setup() {
  Serial.begin(115200);
  pinMode(SENSOR_DO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  connectWiFi();
}

void loop() {
  bool isDry = digitalRead(SENSOR_DO_PIN) == HIGH;

  if (isDry) {
    // Blink the LED
    if (millis() - lastBlink >= BLINK_INTERVAL) {
      lastBlink = millis();
      ledState = !ledState;
      digitalWrite(LED_PIN, ledState);
    }

    // Notify once, then remind every 6 hours if still dry
    if (!notified || millis() - lastNotification >= REMINDER_INTERVAL) {
      if (sendNotification("Your plant needs watering!")) {
        notified = true;
        lastNotification = millis();
      }
    }
  } else {
    ledState = false;
    digitalWrite(LED_PIN, LOW);
    notified = false; // reset so you get a new alert next time it dries out
  }

  delay(50);
}
