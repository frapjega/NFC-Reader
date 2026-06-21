# NFC BLE Reader
A compact ESP32 project that reads NFC/RFID tag UIDs and sends them over BLE as keyboard input.

[![License: CC BY 4.0](https://img.shields.io/badge/License-CC_BY_4.0-ffffff.svg?style=flat-square)](https://creativecommons.org/licenses/by/4.0/) [![Platform: ESP32](https://img.shields.io/badge/platform-ESP32-ff4b00.svg?style=flat-square)](#) [![Protocol: BLE](https://img.shields.io/badge/protocol-BLE-0082fc.svg?style=flat-square)](#)

---



<img src="images/IMG_0.JPG" width="50%"><img src="images/IMG_1.JPG" width="50%">


## Features
- Reads NFC/RFID tag UID using MFRC522 via SPI.
- Sends UID over Bluetooth Low Energy as keyboard text, followed by Enter.
- LED feedback on successful tag detection.
- Built for Arduino IDE deployment to ESP32.

## Hardware

### Components
- ESP32 development board
- MFRC522 NFC/RFID module
- Green LED + 220 Ω resistor

### Wiring

| MFRC522 | ESP32 |
|---------|-------|
| MOSI    | GPIO 11 |
| MISO    | GPIO 12 |
| SCK     | GPIO 13 |
| SDA/SS  | GPIO 5  |
| RST     | GPIO 22 |
| VCC     | 3.3V (do not use 5V) |
| GND     | GND |

LED circuit: `GPIO 4` → `220 Ω resistor` → green LED → `GND`

## Getting Started

### Prerequisites
- [Arduino IDE](https://www.arduino.cc/en/software)
- ESP32 board support ([installation guide](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html))

### Libraries
Install both via **Arduino IDE → Sketh → Include Library → Add .ZIP library**:
- [`MFRC522`](library/MFRC522.zip) in `library/MFRC522.zip` by miguelbalboa
- [`ESP32 BLE Keyboard`](library/ESP32_BLE_Keyboard.zip) in `library/ESP32_BLE_Keyboard.zip` by T-vK


### Installation
1. Clone the repository:
```bash
git clone https://github.com/frapjega/NFC-reader.git
cd NFC_reader
```
2. Open `NFC_reader.ino` in Arduino IDE.
3. Select board: **Tools → Board → ESP32 Dev Module**.
4. Select the correct COM port.
5. Upload to the ESP32.

## Usage
1. Pair the ESP32 as a BLE keyboard on your computer or phone (it appears as **"NFC Reader"**).
2. Open any text editor or input field.
3. Place an ISO 14443A NFC/RFID tag near the MFRC522 antenna.
4. The UID is typed as uppercase hex text, followed by Enter.

Example output: `A3F2B1C0`

## Notes
- Power the MFRC522 at **3.3V only** — 5V will damage the module.
- Only ISO 14443A tags are supported (standard MIFARE cards and key fobs).
- The SPI clock is set to 4 MHz for stability with the MINI module variant.
