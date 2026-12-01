# Smart Green House — Architectural Isometric 3D Digital Twin & ESP32 Hardware Studio

An interactive **3D Architectural Digital Twin**, **10-Module Hardware Simulation Lab**, and **ESP32 Hardware-in-the-Loop Control Interface** built with **Three.js** and **Tailwind CSS**, accompanied by an official **Android Companion App (APK)**.

---

## Key Features

1. **Master Isometric 3D Smart Green House Twin (`index.html`)**
   - **External Water Reservoir & HC-SR04 Sonar Cone**: Interactive water level control with animated ultrasonic depth cone and submersible pump.
   - **Dual Raised Planter Beds & Drip Irrigation**: Flowing water beads along dual-bed drip irrigation tubes and swaying leafy crops.
   - **Solar Harvest & Active LDR Tracker**: Sun orb, solar flux beams, and manual/automatic servo angle control.
   - **Roof UV LED Grow Bars & Canopy Sensor Domes**: Twin UV grow spectrum lights, DHT11 temperature/humidity dome, and BMP280 barometric pressure sensor.
   - **Brushless Cooling Fan & Convective Ventilation**: Animated fan rotor, hinged open roof vent hatch, and convective airflow ribbons.
   - **Central Ultrasonic Mist & Soil Moisture Radar**: Center-aisle mist plume, concentric green soil moisture radar rings, and corner IR flame alarm test mode.
   - **CAD View Modes**: 3D Callout Labels toggle, Exploded CAD view, X-Ray Glass mode, 360° Auto-Tour, and camera presets.

2. **All 10 Individual 3D Hardware Modules Lab**
   - Separate 360° rotatable 3D viewports with dedicated manual sliders and switches for every sensor and actuator.

3. **ESP32 Hardware Pairing (Wi-Fi & USB Web Serial)**
   - Connect a physical **ESP32** board over local Wi-Fi IP or **115200 Baud USB Web Serial** (`firmware/SmartGreenHouse_ESP32.ino` included).

4. **Android Companion App (APK)**
   - Download the official Android controller app directly from the website or via the [Android APK Download Link](https://drive.usercontent.google.com/download?id=1G-IQgPxS6xKyUTYGoOg9Bsg3pNP7MQYg&export=download&authuser=0).

---

## Repository Structure

```text
Smart-Green-House-3D-Twin/
├── index.html                        # Main GitHub Pages entry point (3D Digital Twin Web App)
├── README.md                         # Project documentation & setup guide
├── .gitignore                        # Git ignore rules
└── firmware/
    └── SmartGreenHouse_ESP32.ino     # ESP32 Arduino/PlatformIO firmware with JSON REST & Serial telemetry
```

---

## How to Host on GitHub Pages

1. Create a new repository on GitHub (e.g., `smart-green-house-3d-twin`).
2. Extract all files from `Smart-Green-House-GitHub-Package.zip` and upload them to the root of your repository.
3. Go to **Settings → Pages** in your GitHub repository.
4. Under **Build and deployment → Branch**, select **`main`** and folder **`/ (root)`**, then click **Save**.
5. Your live 3D Smart Green House website will be published at `https://<your-username>.github.io/smart-green-house-3d-twin/`.

---

## ESP32 GPIO Pinout Map

| Component | ESP32 Pin | Protocol / Type |
| :--- | :--- | :--- |
| OLED Display (SSD1306) & BMP280 | `GPIO 21 (SDA)`, `GPIO 22 (SCL)` | I2C |
| DHT11 Temp & Humidity Sensor | `GPIO 04` | Digital One-Wire |
| HC-SR04 Ultrasonic Sensor | `GPIO 05 (TRIG)`, `GPIO 18 (ECHO)` | Digital Pulse |
| Soil Moisture & LDR Sensors | `GPIO 34`, `GPIO 35` | Analog ADC |
| IR Flame / Fire Detector | `GPIO 15` | Digital Input |
| Relays (Pump, Mist, Fan, UV LED) | `GPIO 25`, `GPIO 26`, `GPIO 27`, `GPIO 33` | Digital Output |

---

## Developers

- **Pasindu Kavinda** — Acrylic CAD & Solar Tracker
- **Chathura Gayanath** — ESP32 Firmware & Sensors
- **Nipun Sampath** — Drip Irrigation & Humidifier
- **Harsha Eranda** — 3D Digital Twin & Android App
