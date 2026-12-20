#include <Arduino.h>
#include <WiFi.h>
#include <WiFiManager.h>  // tzapu WiFiManager v2.0.17

// LAB 9: Change XX to YOUR assigned class number (example: 07).
// For Practice Task 3, change this whole AP name and upload again.
const char *PORTAL_AP_NAME = "BCA188-ESP32-XX";

// The onboard BOOT button on an ESP32 DevKit V1 is GPIO0 (active LOW).
// Most standard ESP32-S3 DevKit boards also use GPIO0 for BOOT.
constexpr int BOOT_PIN = 0;
constexpr unsigned long BOOT_HOLD_MS = 3000;
constexpr unsigned long STATUS_INTERVAL_MS = 10000;

WiFiManager wm;
unsigned long bootPressedAt = 0;
unsigned long lastStatusAt = 0;

void onConfigPortal(WiFiManager *manager) {
  Serial.println();
  Serial.println("=== CONFIGURATION PORTAL ACTIVE ===");
  Serial.print("Wi-Fi name: ");
  Serial.println(manager->getConfigPortalSSID());
  Serial.print("Open this IP on your phone: ");
  Serial.println(WiFi.softAPIP());
  Serial.println("Select WiFi, choose a 2.4 GHz network, and enter password.");
  Serial.println("Portal timeout: 180 seconds (3 minutes).");
}

void printConnectedInfo() {
  Serial.println();
  Serial.println("=== WIFI CONNECTED ===");
  Serial.print("Network SSID: ");
  Serial.println(WiFi.SSID());
  Serial.print("Connected IP address: ");
  Serial.println(WiFi.localIP());
  Serial.print("ESP32 MAC address: ");
  Serial.println(WiFi.macAddress());
  Serial.print("Signal RSSI (dBm): ");
  Serial.println(WiFi.RSSI());
  Serial.println("Hold BOOT for 3 seconds to erase saved Wi-Fi settings.");
  Serial.println("======================");
}

void checkBootReset() {
  // BOOT is active LOW. We reset settings only after the button is
  // released, so the ESP32 will not boot into download mode.
  if (digitalRead(BOOT_PIN) == LOW) {
    if (bootPressedAt == 0) {
      bootPressedAt = millis();
    } else if (millis() - bootPressedAt >= BOOT_HOLD_MS) {
      Serial.println();
      Serial.println("[RESET] Three-second BOOT hold detected.");
      Serial.println("[RESET] Release the BOOT button to clear Wi-Fi settings.");
      while (digitalRead(BOOT_PIN) == LOW) {
        delay(20);
      }
      delay(150);  // Simple release debounce
      wm.resetSettings();
      Serial.println("[RESET] Saved Wi-Fi credentials cleared. Restarting...");
      Serial.flush();
      delay(400);
      ESP.restart();
    }
  } else {
    bootPressedAt = 0;
  }
}

void setup() {
  Serial.begin(115200);
  delay(800);
  pinMode(BOOT_PIN, INPUT_PULLUP);

  Serial.println();
  Serial.println("========================================");
  Serial.println("Laboratory Activity 9: ESP32 Wi-Fi Manager");
  Serial.print("Configuration Wi-Fi: ");
  Serial.println(PORTAL_AP_NAME);
  Serial.println("========================================");

  // Never hardcode your home router or phone hotspot credentials in code.
  WiFi.mode(WIFI_STA);
  wm.setAPCallback(onConfigPortal);
  wm.setDebugOutput(true);
  wm.setConnectTimeout(20);
  wm.setSaveConnectTimeout(20);

  // REQUIRED by the lab: exactly 180 seconds / 3 minutes.
  // This must be before wm.autoConnect(...).
  wm.setConfigPortalTimeout(180);

  // Ensure the timeout is not kept alive indefinitely by a phone
  // remaining on the portal or by repeatedly opening the webpage.
  wm.setAPClientCheck(false);
  wm.setWebPortalClientCheck(false);

  Serial.println("Connecting to saved Wi-Fi, or opening setup portal...");
  if (!wm.autoConnect(PORTAL_AP_NAME)) {
    Serial.println();
    Serial.println("[TIMEOUT] Setup not completed / Wi-Fi connection failed.");
    Serial.println("[TIMEOUT] Restarting ESP32 to try again...");
    Serial.flush();
    delay(1000);
    ESP.restart();
  }

  printConnectedInfo();
  lastStatusAt = millis();
}

void loop() {
  // This is active after autoConnect succeeds (normal lab reset test).
  checkBootReset();

  if (millis() - lastStatusAt >= STATUS_INTERVAL_MS) {
    lastStatusAt = millis();
    if (WiFi.status() == WL_CONNECTED) {
      Serial.print("[CONNECTED] ");
      Serial.print(WiFi.SSID());
      Serial.print(" | IP: ");
      Serial.println(WiFi.localIP());
    } else {
      Serial.println("[DISCONNECTED] Wi-Fi lost; press EN/RST to retry if needed.");
    }
  }
  delay(25);
}
