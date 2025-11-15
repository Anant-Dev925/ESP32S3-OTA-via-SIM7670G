/************************************************************
   OTA Update via SIM7670G (ESP32-C6 Mini)
   Author: Anant Dev Mishra
   Ported for ESP32-C6 Mini (RISC-V based)
************************************************************/

#define TINY_GSM_MODEM_SIM7600  // SIM7670G is SIM7600-compatible

#include <TinyGsmClient.h>
#include <ArduinoHttpClient.h>
#include <Update.h>

// ====== SIM7670G MODEM CONFIGURATION ======
#define SerialAT Serial1

//  Adjust these according to your wiring (C6 Mini supports flexible UART routing)
#define MODEM_RX 4    
#define MODEM_TX 5    
#define MODEM_PWRKEY 6 // Optional: connect to SIM7670G PWRKEY if needed

// ====== NETWORK DETAILS ======
const char apn[] = "your-apn-here";  // e.g., "airtelgprs.com"
const char user[] = "";
const char pass[] = "";

// ====== OTA SERVER DETAILS ======
const char server[] = "your-server.com";  // e.g., "example.com"
const int port = 80;

// File paths
String version_path = "/release/version.txt";
String firmware_base_path = "/release/firmware_v";
String current_version = "1.0.0";  // Change per build

// ====== GLOBAL OBJECTS ======
TinyGsm modem(SerialAT);
TinyGsmClient baseClient(modem);
HttpClient client(baseClient, server, port);

// ====== FUNCTION DECLARATIONS ======
bool checkForUpdate(String &newVersion);
bool performOTA(String firmware_url);
void powerOnModem();

// ===========================================================
void setup()
{
  Serial.begin(115200);
  delay(2000);
  Serial.println("\n===========================");
  Serial.println("🚀 ESP32-C6 OTA via SIM7670G");
  Serial.println("===========================");

  // Initialize modem UART
  SerialAT.begin(115200, SERIAL_8N1, MODEM_RX, MODEM_TX);
  delay(300);

  // Optional power control if your board doesn’t auto-start SIM7670G
  powerOnModem();

  Serial.println("🔹 Starting modem...");
  modem.restart();
  delay(2000);

  if (!modem.waitForNetwork(60000L)) {
    Serial.println("❌ Network not found");
    return;
  }
  Serial.println("✅ Network connected");

  if (!modem.gprsConnect(apn, user, pass)) {
    Serial.println("❌ GPRS connection failed");
    return;
  }
  Serial.println("✅ GPRS connected");

  // ---- Check & Perform OTA ----
  String newVersion;
  if (checkForUpdate(newVersion)) {
    Serial.printf("⚙️ New version available: %s\n", newVersion.c_str());
    String firmware_url = firmware_base_path + newVersion + ".bin";
    if (performOTA(firmware_url)) {
      Serial.println("✅ OTA Successful! Rebooting...");
      ESP.restart();
    } else {
      Serial.println("❌ OTA Failed!");
    }
  } else {
    Serial.println("🔸 No update available.");
  }
}

void loop() {
  delay(60000);  // periodic OTA check
}

// ===========================================================
// Power control for SIM7670G
void powerOnModem() {
  pinMode(MODEM_PWRKEY, OUTPUT);
  digitalWrite(MODEM_PWRKEY, LOW);
  delay(1000);
  digitalWrite(MODEM_PWRKEY, HIGH);
  delay(2000);
  digitalWrite(MODEM_PWRKEY, LOW);
  delay(3000);
  Serial.println("🔌 Modem powered ON");
}

// ===========================================================
//  Check version.txt and compare
bool checkForUpdate(String &newVersion) {
  Serial.println("🔍 Checking for update...");

  if (client.connect(server, port)) {
    client.get(version_path);
    int statusCode = client.responseStatusCode();
    String payload = client.responseBody();

    if (statusCode == 200 && payload.length() > 0) {
      payload.trim();
      newVersion = payload;
      Serial.printf("🆕 Online version: %s | Current: %s\n", newVersion.c_str(), current_version.c_str());
      return (newVersion != current_version);
    } else {
      Serial.printf("⚠️ Failed to fetch version.txt (%d)\n", statusCode);
    }
  } else {
    Serial.println("❌ HTTP connection failed.");
  }

  client.stop();
  return false;
}

// ===========================================================
//  Perform OTA Download + Flash Update
bool performOTA(String firmware_url) {
  Serial.println("⬇️ Starting OTA download...");

  if (!client.connect(server, port)) {
    Serial.println("❌ Connection failed");
    return false;
  }

  client.get(firmware_url);
  int statusCode = client.responseStatusCode();

  if (statusCode != 200) {
    Serial.printf("❌ HTTP %d\n", statusCode);
    client.stop();
    return false;
  }

  int contentLength = client.contentLength();
  if (contentLength <= 0) {
    Serial.println("❌ Invalid Content-Length");
    client.stop();
    return false;
  }

  Serial.printf("📦 Firmware size: %d bytes\n", contentLength);
  bool canBegin = Update.begin(contentLength);
  if (!canBegin) {
    Serial.println("❌ Not enough space for OTA");
    client.stop();
    return false;
  }

  uint8_t buff[1024];
  int written = 0;

  while (client.connected() && written < contentLength) {
    size_t len = client.readBytes(buff, sizeof(buff));
    if (len > 0) {
      Update.write(buff, len);
      written += len;
      Serial.printf("\rProgress: %d / %d bytes", written, contentLength);
    }
  }

  Serial.println();
  client.stop();

  if (Update.end()) {
    if (Update.isFinished()) {
      Serial.println("✅ OTA complete");
      return true;
    } else {
      Serial.println("⚠️ OTA not finished properly");
      return false;
    }
  } else {
    Serial.printf("❌ OTA error: %s\n", Update.errorString());
    return false;
  }
}
