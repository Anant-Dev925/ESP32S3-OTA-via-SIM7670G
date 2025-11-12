/************************************************************
   OTA Update via SIM7670G (ESP32-S3 onboard SIM module)
   Author: Anant Dev Mishra setup version
************************************************************/
#define TINY_GSM_MODEM_SIM7600

#include <TinyGsmClient.h>
#include <ArduinoHttpClient.h>
#include <Update.h>

// ====== SIM7670G MODEM CONFIGURATION ======
#define SerialAT Serial1

// These pins may vary depending on your board — many NORVI/industrial boards
// internally route them already.
#define MODEM_RX 17
#define MODEM_TX 18
#define MODEM_PWRKEY 4 // optional if controlled internally

// ====== NETWORK DETAILS ======
const char apn[] = "your-apn-here"; // e.g. "airtelgprs.com"
const char user[] = "";
const char pass[] = "";

// ====== OTA SERVER DETAILS ======
const char server[] = "your-server.com"; // e.g. "example.com"
const int port = 80;

// Your file paths
String version_path = "/release/version.txt";
String firmware_base_path = "/release/firmware_v";
String current_version = "1.0.0"; // Change this with every firmware build

/// ----- TinyGSM + SSLClient + HTTP Client Setup -----
TinyGsm modem(SerialAT);
TinyGsmClient baseClient(modem);

HttpClient client(baseClient, server, port);

// ====== FUNCTION DECLARATIONS ======
bool checkForUpdate(String &newVersion);
bool performOTA(String firmware_url);

// ===========================================================
void setup()
{
    Serial.begin(115200);
    delay(3000);
    Serial.println("\n===========================");
    Serial.println("🚀 ESP32-S3 OTA via SIM7670G");
    Serial.println("===========================");

    // Initialize modem serial (internally connected)
    SerialAT.begin(115200, SERIAL_8N1, MODEM_RX, MODEM_TX);
    delay(200);

    Serial.println("🔹 Starting modem...");
    modem.restart();
    delay(1000);

    if (!modem.waitForNetwork())
    {
        Serial.println("❌ Network not found");
        return;
    }
    Serial.println("✅ Network connected");

    if (!modem.gprsConnect(apn, user, pass))
    {
        Serial.println("❌ GPRS connection failed");
        return;
    }
    Serial.println("✅ GPRS connected");

    // ---- Check & Perform OTA ----
    String newVersion;
    if (checkForUpdate(newVersion))
    {
        Serial.printf("⚙️ New version available: %s\n", newVersion.c_str());
        String firmware_url = firmware_base_path + newVersion + ".bin";
        if (performOTA(firmware_url))
        {
            Serial.println("✅ OTA Successful! Rebooting...");
            ESP.restart();
        }
        else
        {
            Serial.println("❌ OTA Failed!");
        }
    }
    else
    {
        Serial.println("🔸 No update available.");
    }
}

void loop()
{
    // You can put normal program logic here
    delay(60000); // periodic OTA check interval (optional)
}

// ===========================================================
//  Check version.txt and compare
bool checkForUpdate(String &newVersion)
{
    Serial.println("🔍 Checking for update...");

    if (client.connect(server, port))
    {
        client.get(version_path);
        int statusCode = client.responseStatusCode();
        String payload = client.responseBody();

        if (statusCode == 200 && payload.length() > 0)
        {
            payload.trim();
            newVersion = payload;
            Serial.printf("🆕 Online version: %s | Current: %s\n", newVersion.c_str(), current_version.c_str());
            return (newVersion != current_version);
        }
        else
        {
            Serial.printf("⚠️ Failed to fetch version.txt (%d)\n", statusCode);
        }
    }
    else
    {
        Serial.println("❌ HTTPS connection failed.");
    }

    client.stop();
    return false;
}

// ===========================================================
//  Perform OTA Download + Flash Update
bool performOTA(String firmware_url)
{
    Serial.println("⬇️ Starting OTA download...");

    if (!client.connect(server, port))
    {
        Serial.println("❌ Connection failed");
        return false;
    }

    client.get(firmware_url);
    int statusCode = client.responseStatusCode();

    if (statusCode != 200)
    {
        Serial.printf("❌ HTTP %d\n", statusCode);
        client.stop();
        return false;
    }

    int contentLength = client.contentLength();
    if (contentLength <= 0)
    {
        Serial.println("❌ Invalid Content-Length");
        client.stop();
        return false;
    }

    Serial.printf("📦 Firmware size: %d bytes\n", contentLength);
    bool canBegin = Update.begin(contentLength);
    if (!canBegin)
    {
        Serial.println("❌ Not enough space for OTA");
        client.stop();
        return false;
    }

    uint8_t buff[1024];
    int written = 0;

    while (client.connected() && written < contentLength)
    {
        size_t len = client.readBytes(buff, sizeof(buff));
        if (len > 0)
        {
            Update.write(buff, len);
            written += len;
            Serial.printf("\rProgress: %d / %d bytes", written, contentLength);
        }
    }

    Serial.println();
    client.stop();

    if (Update.end())
    {
        if (Update.isFinished())
        {
            Serial.println("✅ OTA complete");
            return true;
        }
        else
        {
            Serial.println("⚠️ OTA not finished properly");
            return false;
        }
    }
    else
    {
        Serial.printf("❌ OTA error: %s\n", Update.errorString());
        return false;
    }
}
