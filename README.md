# TrashTrack — Smart Waste Management System

TrashTrack is an IoT-based smart waste management system. ESP32 microcontrollers with ultrasonic sensors monitor real-time fill levels of trash bins, a Node.js backend collects and serves that data, a web dashboard visualizes bin status and lets users report issues, and a TensorFlow.js (Teachable Machine) model classifies waste images as **Recyclable** or **Organic**.

## Features

- **Real-time bin monitoring** — ultrasonic sensors on each bin measure fill level and stream it to the dashboard every few seconds.
- **Visual fill indicators** — onboard LEDs (green / yellow / red) reflect fill level directly on the hardware, plus color-coded bars on the web dashboard.
- **Web dashboard** — live view of all bins with fill percentage, built with plain HTML/CSS/JS and Chart.js.
- **Waste reporting** — users can report a problem with a specific bin through a popup form, submitted to the backend.
- **Waste classification** — a Teachable Machine–trained image model (TensorFlow.js) classifies uploaded waste images as `RECYCLE` or `ORGANIC`.
- **Buzzer alert** (WASTE-WEBSERVER-2 variant) — audible alert when a bin is nearly full.

## Architecture

```
ESP32 (ultrasonic sensors + LEDs) --HTTP--> Node.js/Express server --HTTP--> Web dashboard
                                                                   \--> Waste classification page (TensorFlow.js)
```

## Project Structure

```
TRASHTRACK2/
├── server.js                        # Express backend: bin data, waste reports, classification API
├── package.json
├── public/                          # Web dashboard (served by server.js)
│   ├── index.html
│   ├── script.js
│   ├── styles.css
│   ├── charts.js
│   └── bins.json
├── trashtrack/
│   └── trashtrack.ino               # ESP32 firmware: dual ultrasonic sensors + status LEDs
├── WASTE-WEBSERVER/
│   ├── WASTE-WEBSERVER.ino          # ESP32 firmware variant serving bin data directly
│   └── WASTE-WEBSERVER-2/
│       └── WASTE-WEBSERVER-2.ino    # Variant with buzzer alert
└── trash classification/
    ├── index.html                   # Waste image classification page
    └── my_model/                    # Teachable Machine model (TensorFlow.js)
        ├── model.json
        ├── weights.bin
        └── metadata.json
```

## Tech Stack

- **Hardware:** ESP32, HC-SR04 ultrasonic sensors, LEDs, buzzer
- **Firmware:** Arduino (C++) — `WiFi.h`, `HTTPClient.h` / `WebServer.h`
- **Backend:** Node.js, Express, Axios, CORS, body-parser, Multer
- **Frontend:** HTML, CSS, JavaScript, Chart.js
- **Machine Learning:** TensorFlow.js, Google Teachable Machine (image classification)

## Getting Started

### Prerequisites

- [Node.js](https://nodejs.org/) (v16+)
- Arduino IDE with ESP32 board support
- An ESP32 board with two HC-SR04 ultrasonic sensors and status LEDs wired up

### 1. Backend server

```bash
npm install
npm start
```

The server runs at `http://localhost:5000` and serves the dashboard from `public/`.

### 2. ESP32 firmware

1. Open `trashtrack/trashtrack.ino` (or one of the `WASTE-WEBSERVER` variants) in the Arduino IDE.
2. Replace the placeholder Wi-Fi credentials with your own:
   ```cpp
   const char* ssid = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   ```
3. Update the server URL/IP constant to match the machine running the Node.js backend.
4. Flash the sketch to your ESP32.

Update `ESP32_IP` in [server.js](server.js) to match your ESP32's actual IP address on the network.

### 3. Waste classification page

Serve the `trash classification/` folder (e.g. with any static file server on port 8000, since the dashboard's "Classification" button links to `http://localhost:8000/`) and open it in a browser to upload and classify a waste image.

## API Endpoints

| Method | Endpoint          | Description                                  |
|--------|-------------------|-----------------------------------------------|
| GET    | `/bins`           | Fetches current fill levels from the ESP32   |
| POST   | `/report-waste`   | Submits a waste/bin issue report             |
| POST   | `/classify-waste` | Classifies a waste type string (demo logic)  |

## License

ISC
