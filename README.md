<!-- Inline SVG banner: GitHub allows inline SVG inside Markdown -->
<!-- This SVG uses system fonts so it renders reliably on GitHub -->
<p align="center">
  <svg xmlns="http://www.w3.org/2000/svg" width="900" height="140" viewBox="0 0 900 140" preserveAspectRatio="xMidYMid meet">
    <rect width="100%" height="100%" rx="12" fill="#0b1220"/>
    <g transform="translate(24,18)">
      <text x="0" y="48" font-family="Segoe UI, Roboto, Arial, sans-serif" font-size="34" fill="#ffffff" font-weight="700">ESP32-S3 OTA via SIM7670G</text>
      <text x="0" y="84" font-family="Segoe UI, Roboto, Arial, sans-serif" font-size="14" fill="#9aa4b2">Wireless Over-The-Air firmware updates using onboard SIM (SIM7670G)</text>
      <g transform="translate(740,10)">
        <rect x="0" y="0" rx="8" width="120" height="56" fill="#1f6feb"/>
        <text x="60" y="34" font-family="Segoe UI, Roboto, Arial, sans-serif" font-size="13" fill="#fff" font-weight="600" text-anchor="middle">Anant-Dev925</text>
      </g>
    </g>
  </svg>
</p>

# ESP32-S3 OTA via SIM7670G

**Author:** Anant Dev Mishra  
**Repo:** `ESP32S3-OTA` — Over-the-air firmware updates using an onboard SIM7670G module.

---

## Quick summary

This repository demonstrates a working OTA flow for ESP32-S3 devices that contain an onboard SIM7670G modem. The device checks a hosted `version.txt`, downloads a `.bin` when a newer version exists, and flashes it using the standard `Update` API.

- Connectivity: GSM / GPRS / LTE via SIM7670G
- Transport: HTTP (Hostinger or any HTTP host) — simple, reliable for cellular OTA
- Libraries: `TinyGSM`, `ArduinoHttpClient`, `Update`
- Security: Transport encryption can be added later (HTTPS). For cellular OTA prototypes, plain HTTP is commonly used for reliability.

---

## Usage

1. Upload `firmware_vX.Y.Z.bin` and `version.txt` to your server (e.g. `yourdomain.com/release/`).
2. `version.txt` must contain a single line like `1.0.1`.
3. Flash `OTA_Code.ino` to your ESP32-S3 (board with SIM7670G).
4. On boot, the device will:
   - Connect to the cellular network
   - Fetch `version.txt`
   - If a newer version is found, download and flash the `.bin`
   - Reboot into the new firmware

---

## Files

- `OTA_Code.ino` — Main Arduino sketch implementing the OTA logic
- `release/` — Place your server-side files here (for reference)
  - `version.txt`
  - `firmware_v1.0.1.bin`

---

## Example serial log
