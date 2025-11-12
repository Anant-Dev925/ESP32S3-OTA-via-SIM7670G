🚀 ESP32-S3 OTA Update via SIM7670G (GSM/LTE)
Author: Anant Dev Mishra

📅 Project Type: Embedded IoT / Remote Firmware Management
🧠 Platform: ESP32-S3 + SIM7670G (onboard module)
🌐 OTA Server: Hostinger (HTTP)

📝 Project Overview

This project implements Over-The-Air (OTA) firmware updates for the ESP32-S3, leveraging the SIM7670G GSM/LTE module for internet connectivity.

The device connects to a mobile network via GPRS/4G, checks a remote server for new firmware, and downloads + installs updates completely autonomously — no Wi-Fi required.

It’s ideal for:

Industrial IoT devices

Remote sensor nodes

Smart meters or controllers deployed in the field

⚙️ Features

✅ Full OTA update over GSM/LTE
✅ Uses TinyGSM + HTTPClient for network communication
✅ Automatic version checking via version.txt
✅ Incremental update naming (v1.0.0 → v1.0.1 → v1.0.2 ...)
✅ Lightweight & stable OTA process
✅ Supports Hostinger (or any HTTP server) as OTA backend
✅ Logs progress and handles errors gracefully

🧩 Directory Structure
ESP32S3-OTA/
│
├── OTA_Code.ino # Main firmware
├── release/
│ ├── firmware_v1.0.0.bin # Initial firmware
│ ├── firmware_v1.0.1.bin # Updated firmware
│ └── version.txt # Latest version indicator
└── README.md

🧠 How It Works

1️⃣ On boot, ESP32-S3 initializes the SIM7670G modem and connects to the network via GPRS.
2️⃣ It requests http://yourdomain.com/release/version.txt from the OTA server.
3️⃣ If a newer version number is found, it constructs the firmware path:

http://yourdomain.com/release/firmware_vX.X.X.bin

4️⃣ The .bin file is downloaded in chunks and flashed directly into program memory using the Update library.
5️⃣ After successful flashing, the ESP automatically reboots into the new firmware.

🌐 Setting Up the OTA Server (Hostinger Example)

1️⃣ Upload your firmware and version files to:

public_html/release/

2️⃣ Example file layout:

public_html/
└── release/
├── firmware_v1.0.1.bin
└── version.txt

3️⃣ version.txt content:

1.0.1

4️⃣ Verify these URLs open in your browser:

http://yourdomain.com/release/version.txt
http://yourdomain.com/release/firmware_v1.0.1.bin

💻 Required Libraries

Install these from the Arduino Library Manager:

TinyGSM by v1.0.0+

ArduinoHttpClient

Update (built-in for ESP32)

⚡ Serial Output Example
🚀 ESP32-S3 OTA via SIM7670G
===========================
🔹 Starting modem...
✅ Network connected
✅ GPRS connected
🔍 Checking for update...
🆕 Online version: 1.0.1 | Current: 1.0.0
⚙️ New version available: 1.0.1
⬇️ Starting OTA download...
📦 Firmware size: 315648 bytes
✅ OTA complete
✅ OTA Successful! Rebooting...

🧰 Notes

HTTP (port 80) is used for simplicity. HTTPS can be added later with valid certificates.

Always ensure stable GSM signal during OTA.

After each update, increment version in version.txt and rename .bin accordingly.

🧾 License

This project is released under the MIT License — you’re free to use, modify, and share with attribution.

⭐ Acknowledgments

Special thanks to:

TinyGSM & ArduinoHttpClient developers

The ESP32 community

Everyone building open-source IoT systems 💚

💬 Built with patience, persistence, and a few late-night coffee breaks. ☕
– Anant Dev Mishra
