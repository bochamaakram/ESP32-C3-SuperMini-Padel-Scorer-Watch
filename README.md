# ESP32-C3 SuperMini Padel Scorer Watch 🎾⌚

An open-source, wearable padel score tracker powered by the **ESP32-C3 SuperMini** microcontroller board, a 16x2 LCD display, and dynamic tactile score adjustment buttons.

---

## 📸 Preview & Wiring Diagram

| **Watch Hardware Preview** | **Wokwi Wiring & Schematic** |
| :---: | :---: |
| <img src="docs/images/watch_preview.jpeg" alt="ESP32-C3 Padel Watch Preview" width="400"/> | <img src="docs/images/wiring_diagram.png" alt="ESP32-C3 Wiring Diagram" width="400"/> |

---

## 🚀 Features

- **Padel Scoring Logic**: Incremental score tracking following padel / tennis scoring standards (`0` ➔ `15` ➔ `30` ➔ `40` ➔ Game Point).
- **Automated Game & Set Counter**: Automatically updates **Games** and **Sets** upon winning game points.
- **Undo / Decrement Functionality**: Red button (`-`) decreases score/games/sets in case of score misclicks or point reversals.
- **Debounced Buttons**: Hardware interrupt/polling delay prevents accidental double-clicks on button presses.
- **Compact & Lightweight**: Tailored specifically for ESP32-C3 SuperMini and 16x2 LCD screen setups.

---

## 🛠️ Hardware Requirements

- **Microcontroller**: ESP32-C3 SuperMini
- **Display**: 16x2 LCD Character Display (HD44780 or equivalent)
- **Input**:
  - 1x Blue Push Button (`+` / Increment Score)
  - 1x Red Push Button (`-` / Decrement Score)
- **Power**: 3.7V LiPo Battery or 5V Power Bank USB input

---

## 📌 Pinout Connections

### LCD 1602 Display to ESP32-C3 SuperMini

| LCD 1602 Pin | ESP32-C3 SuperMini Pin | Description |
| :--- | :--- | :--- |
| **VSS** | `GND` | Ground |
| **VDD** | `5V` | Power Supply |
| **V0** | `GND` | Contrast (tied to GND) |
| **RS** | `GPIO 0` | Register Select |
| **RW** | `GND` | Read/Write |
| **E** | `GPIO 1` | Enable |
| **D4** | `GPIO 5` | Data Bit 4 |
| **D5** | `GPIO 6` | Data Bit 5 |
| **D6** | `GPIO 7` | Data Bit 6 |
| **D7** | `GPIO 8` | Data Bit 7 |
| **A** | `5V` | Backlight Anode (+) |
| **K** | `GND` | Backlight Cathode (-) |

### Push Buttons

| Component | Pin Connection | Description |
| :--- | :--- | :--- |
| **Blue Button (+)** | `GPIO 4` & `GND` | Increment Point / Win Game |
| **Red Button (-)** | `GPIO 3` & `GND` | Decrement Point / Revert Game |

---

## ⚡ Getting Started & Installation

### 1. Prerequisites
- [PlatformIO IDE](https://platformio.org/) installed inside VS Code.
- [LiquidCrystal](https://github.com/arduino-libraries/LiquidCrystal) library installed in PlatformIO.

### 2. PlatformIO Configuration (`platformio.ini`)
Add `LiquidCrystal` to your `platformio.ini` dependencies:

```ini
[env:esp32-c3-devkitm-1]
platform = espressif32
board = esp32-c3-devkitm-1
framework = arduino
monitor_speed = 115200
lib_deps = 
    adafruit/Adafruit SSD1306@^2.5.9
    adafruit/Adafruit GFX Library@^1.11.9
    fmalpartida/LiquidCrystal@^1.5.0
```

### 3. Build & Flash
Connect your ESP32-C3 SuperMini board via USB and run:

```bash
# Build the firmware
platformio run

# Upload to ESP32-C3
platformio run --target upload
```

---

## 🎮 Simulation (Wokwi)

You can preview and test the full circuit layout and code simulation using [Wokwi](https://wokwi.com/):
- Configuration files are provided in [`diagram.json`](diagram.json) and [`wokwi.toml`](wokwi.toml).
