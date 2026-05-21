# 📟 ESP32 Multi-Function OLED Device with Calculator

A feature-rich, interactive, multi-functional firmware for the **ESP32** utilizing a **128x64 I2C OLED display** (compatible with SSD1306/SH1106), a buzzer, an LED, and a 6-button navigation pad. This project features a robust scrollable menu system, WiFi utility tools, network time synchronization (NTP), a web-connected text display, a built-in game, and a custom on-screen graphical calculator.

---

## 🚀 Key Features

*   **📱 Scrollable UI Menu:** A smooth, scrollable vertical menu displaying up to 4 items simultaneously with active cursor wrapping.
*   **📶 WiFi Utilities:**
    *   **WiFi Scan:** Scans and lists all nearby networks.
    *   **WiFi Connect:** Connects to a preset access point, displaying connection status and local IP.
*   **⏰ NTP Clock:** Syncs with online NTP servers to display a real-time digital clock (requires WiFi connection).
*   **🎮 Button Mashing Game:** A 5-second reaction time game. Mash the select button as fast as you can to score points!
*   **🌐 Web Input Server:** Spawns a local HTTP server that lets you type text on any web browser connected to the same network and displays the input text on the OLED screen in real-time.
*   **🧮 Graphical On-Screen Calculator:** A visual grid-based calculator utilizing a 5-column cursor grid for standard mathematical operations (`+`, `-`, `*`, `/`) supporting floating-point results and inline correction (`DEL`).
*   **🤖 Flux Garage RoboEyes:** Interactive, animated robot eyes with customizable mood changes (ANGRY, TIRED, DEFAULT) controlled via physical buttons.
*   **🔊 Audio & Visual Feedback:** Custom startup melodies and audible button clicks via buzzer, combined with an status LED toggle function.

---

## 🛠️ Hardware Requirements & Pinout

### Components Needed:
1.  **ESP32** Dev Kit (e.g., ESP32-WROOM-32)
2.  **SSD1306 or SH1106 128x64 OLED Display** (I2C interface)
3.  **6x Tactile Push Buttons** (configured with internal pull-ups)
4.  **Buzzer** (Active or passive)
5.  **LED** (Built-in Pin 2 or external)
6.  Connecting wires and a breadboard

### 🔌 Pin Configuration

| Component Name | ESP32 GPIO Pin | Connection Type / Mode |
| :--- | :---: | :---: |
| **OLED SDA** | `GPIO 21` (Default) | I2C Data |
| **OLED SCL** | `GPIO 22` (Default) | I2C Clock |
| **Button UP** | `GPIO 32` | INPUT_PULLUP (Active Low) |
| **Button DOWN** | `GPIO 33` | INPUT_PULLUP (Active Low) |
| **Button LEFT** | `GPIO 13` | INPUT_PULLUP (Active Low) |
| **Button RIGHT**| `GPIO 12` | INPUT_PULLUP (Active Low) |
| **Button SELECT**| `GPIO 14` | INPUT_PULLUP (Active Low) |
| **Button BACK** | `GPIO 27` | INPUT_PULLUP (Active Low) |
| **Buzzer** | `GPIO 25` | OUTPUT |
| **LED** | `GPIO 2` | OUTPUT (ESP32 Built-in LED) |

---

## 💻 Library Dependencies

Ensure the following libraries are installed in your Arduino IDE or `platformio.ini`:

1.  **U8g2** (by Oliver) - Used for the main menu and general text drawing.
2.  **Adafruit GFX Library** - Base graphics library.
3.  **Adafruit SH110X** - Driver library for SH1106 displays.
4.  **FluxGarage_RoboEyes** - For animating the robotic eyes.
5.  **WiFi** & **WebServer** (Built-in ESP32 libraries)
6.  **Time** (Built-in Standard Library)

---

## 🎮 How to Control & Navigate

When in the **Main Menu**:
*   **UP / DOWN** - Scroll through the options (WiFi Scan, WiFi Connect, Clock, About, Sound Test, Game, Web Input, LED Toggle, Flux Eye, Calculator).
*   **SELECT** - Open the chosen application.
*   **BACK** - Exit current screen / application to return to the main menu.

### App-Specific Controls:

*   **🧮 Calculator:**
    *   Use **UP, DOWN, LEFT, RIGHT** buttons to move the cursor grid.
    *   Press **SELECT** to enter the highlighted character/number/operator.
    *   Select `DEL` to remove the last character.
    *   Select `OK` to evaluate the expression (supports simple left-to-right float calculations).
    *   Press **BACK** to exit to the main menu.
*   **🤖 Flux Eye:**
    *   Press **UP** to set mood to `ANGRY`.
    *   Press **DOWN** to set mood to `TIRED`.
    *   Press **SELECT** to set mood to `DEFAULT` (normal).
    *   Press **BACK** to exit to the main menu.
*   **🌐 Web Input:**
    *   Connect to the local IP displayed on the screen using a browser.
    *   Type in the input box on the web page to update the OLED display in real-time.
    *   Press **BACK** to stop the server and return.
*   **📶 WiFi Scan:**
    *   Use **UP / DOWN** to scroll through scanned network names.
    *   Press **BACK** to exit.

---

## ⚙️ Configuration & Customization

Before uploading, you may want to modify the following variables in [OLEDwithcalculator.ino](OLEDwithcalculator.ino):

### 1. WiFi Credentials
Change the default SSID and password to match your home router:
```cpp
const char* ssid = "Your_WiFi_SSID";
const char* password = "Your_WiFi_Password";
```

### 2. Timezone Settings
Adjust your timezone offset (GMT offset in seconds) to display the correct local time:
```cpp
const long gmtOffset_sec = 21600; // Offset for GMT+6 (e.g. 6 hours * 3600 seconds)
const int daylightOffset_sec = 0; // Set daylight savings if applicable
```

---

## 🛠️ Installation & Setup

1.  Open the Arduino IDE.
2.  Install the required libraries listed under the [Library Dependencies](#-library-dependencies) section via the **Library Manager** (`Ctrl+Shift+I`).
3.  Add ESP32 board support in Arduino IDE (File -> Preferences -> Additional Board Manager URLs: `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`).
4.  Open the `OLEDwithcalculator.ino` file.
5.  Select your ESP32 board model (e.g., `ESP32 Dev Module`) and correct COM Port.
6.  Click **Upload** (`Ctrl+U`).

---

## 👨‍💻 Author

Created with ❤️ by **Farhan**. Feel free to customize and expand it!
