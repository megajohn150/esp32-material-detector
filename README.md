<div align="center">

# Material AI Detector

### A local AI model recognises what an object is made of, and an ESP32 lights the matching LED

<p>
  <img src="https://img.shields.io/badge/ESP32-E7352C?style=for-the-badge&logo=espressif&logoColor=white" alt="ESP32">
  <img src="https://img.shields.io/badge/Arduino-00878F?style=for-the-badge&logo=arduino&logoColor=white" alt="Arduino">
  <img src="https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++">
  <img src="https://img.shields.io/badge/JavaScript-F7DF1E?style=for-the-badge&logo=javascript&logoColor=black" alt="JavaScript">
  <img src="https://img.shields.io/badge/HTML5-E34F26?style=for-the-badge&logo=html5&logoColor=white" alt="HTML5">
  <img src="https://img.shields.io/badge/CSS-1572B6?style=for-the-badge&logo=css&logoColor=white" alt="CSS">
</p>
<p>
  <img src="https://img.shields.io/badge/Ollama-000000?style=for-the-badge&logo=ollama&logoColor=white" alt="Ollama">
  <img src="https://img.shields.io/badge/model-d3:4b-555555?style=for-the-badge" alt="Model: d3:4b">
  <img src="https://img.shields.io/badge/AI-runs_locally-555555?style=for-the-badge" alt="AI runs locally">
  <img src="https://img.shields.io/badge/framework-none-555555?style=for-the-badge" alt="No framework">
  <img src="https://img.shields.io/badge/build_step-none-555555?style=for-the-badge" alt="No build step">
</p>

> Drop a photo. The model picks metal, glass or plastic. The right LED lights up.

<img src="screenshots/result.png" alt="Detected material, probabilities and the LED that was switched on" width="820">

</div>

---

## Overview

A small sorting demo, the first step towards a waste segregator. You drop a photo of an object
into a web page. A vision model running on your own computer through [Ollama](https://ollama.com)
decides whether the object is **metal**, **glass** or **plastic**. The page then tells an ESP32
over Wi-Fi to light the LED for that material.

The model runs locally: no cloud, no API key, no account. The page is one HTML file with plain
JavaScript and the ESP32 runs one Arduino sketch.

## How it works

```
 photo ──▶ index.html ──▶ Ollama (d3:4b) ──▶ metal / glass / plastic / unknown
                │
                └──▶ GET http://<ESP32 IP>/<pin>/on ──▶ ESP32 lights the LED
```

1. The page sends the photo and a classification prompt to Ollama's `/v1/systemone` endpoint
   (`http://localhost:11434`), asking the `d3:4b` model to pick one of four categories.
2. The model answers with its choice, a confidence and a probability for every category.
3. The page shows the result and sends `GET /<pin>/on` to the ESP32.
4. The ESP32 switches that LED on and the other two off, so only one LED is lit at a time.

| Material | GPIO | Request sent to the ESP32 |
|---|---|---|
| Metal | 18 | `/18/on` |
| Glass | 19 | `/19/on` |
| Plastic | 21 | `/21/on` |
| Unknown | none | nothing is sent |

The model answers `unknown` when it cannot tell, or when the object is made of something else
(wood, paper, fabric and so on).

<p align="center">
  <img src="screenshots/upload.png" alt="Photo uploaded and ready to analyse" width="560">
</p>

## What you need

### Hardware

| Part | Amount | Notes |
|---|---|---|
| ESP32 board | 1 | any ESP32 DevKit (for example ESP32-WROOM-32) |
| LED | 3 | one per material, any colours you like |
| Resistor 220 Ω | 3 | anything from 220 Ω to 330 Ω works |
| Breadboard and jumper wires | | |
| USB cable | 1 | it must carry data, not only charge |

### Software

| Tool | Purpose |
|---|---|
| [Ollama](https://ollama.com/download) **0.40.9 or newer** | runs the AI model locally (older versions do not have `/v1/systemone`) |
| [`d3:4b`](https://ollama.com/library/d3:4b) model | vision model that picks the material, about **5.6 GB** to download |
| [Arduino IDE 2](https://www.arduino.cc/en/software) | uploads the sketch to the ESP32 |
| ESP32 board package by Espressif | adds ESP32 boards and the `WiFi` and `WebServer` libraries |
| A modern browser | Chrome, Safari, Firefox or Edge |

The model page recommends a computer with **16 GB of RAM** for `d3:4b`.

### Network

The computer and the ESP32 must be on **the same Wi-Fi network**. The ESP32 only supports
**2.4 GHz** Wi-Fi, so a 5 GHz-only network will not work. A phone hotspot is the easiest option.

## Setup

### 1. Install Ollama

<details>
<summary><b>macOS</b></summary>
<br/>

Download the app from [ollama.com/download](https://ollama.com/download), move it to
Applications and open it. Or install it with Homebrew:

```bash
brew install ollama
```

</details>

<details>
<summary><b>Windows</b></summary>
<br/>

Download and run the installer from [ollama.com/download](https://ollama.com/download).
Ollama then runs in the background and shows an icon in the system tray.

</details>

<details>
<summary><b>Linux</b></summary>
<br/>

```bash
curl -fsSL https://ollama.com/install.sh | sh
```

</details>

Check that the version is **0.40.9 or newer**:

```bash
ollama --version
```

### 2. Download the model

```bash
ollama pull d3:4b
```

This downloads about 5.6 GB, once. After that the model works offline.

### 3. Start Ollama

The desktop app on macOS and Windows starts the server by itself. If you installed only the
command line (Homebrew, Linux), start it in a separate terminal and keep it open:

```bash
ollama serve
```

Check that it is running and that the model is there:

```bash
curl http://localhost:11434/api/tags
```

The answer should list `d3:4b`.

### 4. Wire the LEDs

Each LED goes from a GPIO pin, through a resistor, to ground:

```
GPIO 18 ──[220 Ω]──▶|── GND     metal
GPIO 19 ──[220 Ω]──▶|── GND     glass
GPIO 21 ──[220 Ω]──▶|── GND     plastic
```

The long leg of the LED (anode, `+`) goes towards the GPIO pin and the short leg (cathode, `−`)
goes to **GND**.

### 5. Flash the ESP32

1. In Arduino IDE open **Settings** and add this URL under *Additional boards manager URLs*:

   ```
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```

2. Open **Boards Manager**, search for `esp32` and install **esp32 by Espressif Systems**.
3. Open `segregator.ino`. Arduino IDE wants the sketch inside a folder with the same name, so
   let it create the `segregator/` folder when it asks.
4. Put your Wi-Fi name and password in the sketch:

   ```cpp
   const char* ssid = "YOUR_SSID";
   const char* password = "YOUR_PASSWORD";
   ```

5. Select the board (**Tools → Board → esp32 → ESP32 Dev Module**) and the port it is connected to.
6. Click **Upload**. If it stops at `Connecting...`, hold the **BOOT** button on the board until
   the upload starts.
7. Open **Tools → Serial Monitor** at **115200** baud and press the **EN / RST** button. The ESP32
   connects to Wi-Fi and prints its IP address:

   ```
   WiFi connected.
   IP address:
   192.168.1.42
   ```

You can open that address in a browser to test the LEDs by hand. The ESP32 serves a simple page
with an ON/OFF button for every pin.

### 6. Point the page at your ESP32

Put the IP address from the Serial Monitor in `index.html`:

```js
const ESP32_URL = "http://192.168.1.42";
```

### 7. Open the page

Serve the folder locally and open the page:

```bash
python3 -m http.server 8000
```

Then go to http://localhost:8000. Opening `index.html` straight from disk also works.

Drop a photo, click **Analyze image**, and the LED for the detected material lights up.

## Configuration

Everything is set at the top of the files, there is no config file.

| Setting | File | Default |
|---|---|---|
| `ssid`, `password` | `segregator.ino` | your Wi-Fi |
| `output18`, `output19`, `output21` | `segregator.ino` | GPIO pins of the LEDs |
| `ESP32_URL` | `index.html` | IP address of the ESP32 |
| `API_URL` | `index.html` | `http://localhost:11434/v1/systemone` |
| `MODEL` | `index.html` | `d3:4b` |
| `ledMapping` | `index.html` | material → GPIO pin |
| `prompt`, `categories` | `index.html` | what the model is asked and which answers it may give |

## Troubleshooting

<details>
<summary><b>"Error: Failed to fetch" right after clicking Analyze</b></summary>
<br/>

The page cannot reach Ollama. Check that Ollama is running (`curl http://localhost:11434/api/tags`)
and that `ollama --version` is 0.40.9 or newer. If the browser console shows a CORS error, you
opened the page from an address Ollama does not trust by default. Open it from `localhost` as in
step 7, or allow your address with the `OLLAMA_ORIGINS` environment variable and restart Ollama.

</details>

<details>
<summary><b>"model not found"</b></summary>
<br/>

Run `ollama pull d3:4b` again and check that the name in `MODEL` matches exactly.

</details>

<details>
<summary><b>The page says the request was sent, but no LED lights up</b></summary>
<br/>

The page sends the request in `no-cors` mode because the ESP32 does not send CORS headers. That
means the browser cannot see whether the ESP32 actually answered. Check that:

- the ESP32 and the computer are on the same network,
- `ESP32_URL` matches the IP from the Serial Monitor (it can change after a restart of the router or hotspot),
- the ESP32's own page at that IP opens in the browser and its buttons light the LEDs,
- the LEDs are not the wrong way round (long leg towards the GPIO pin).

</details>

<details>
<summary><b>The ESP32 prints dots forever and never connects</b></summary>
<br/>

The Wi-Fi name or password is wrong, or the network is 5 GHz only. The ESP32 supports 2.4 GHz
only. Phone hotspots often have a setting that forces 2.4 GHz.

</details>

<details>
<summary><b>The analysis is very slow</b></summary>
<br/>

The first request loads the model into memory, which can take a while. Later requests are faster.
On a computer with less than 16 GB of RAM the model may be slow or fail to load.

</details>

## Known limitations

- The model can be wrong. Shiny plastic and clear plastic are the classic mistakes, which is why
  the prompt warns the model about them. The probabilities are the model's own estimates, not
  measured accuracy.
- The page cannot confirm that the ESP32 received the request (see Troubleshooting).
- The ESP32's IP address is written into `index.html`, so it has to be updated when it changes.
- The ESP32 web server has no password. Anyone on the same network can switch the LEDs.

## Project layout

```
index.html        web page: upload, call to the model, results, LED control
segregator.ino    ESP32 firmware: Wi-Fi, web server on port 80, one LED per material
screenshots/      images used in this README
```

## Credits

- The ESP32 web server is based on the
  [ESP32 Web Server beginner's guide](https://RandomNerdTutorials.com/esp32-web-server-beginners-guide/)
  by Rui Santos & Sara Santos, Random Nerd Tutorials.
- [`d3`](https://ollama.com/library/d3) is a model family from vLLM Semantic Router, released
  under the Apache 2.0 license.

---

<div align="center">
  <sub>Built with ☕ and a breadboard full of LEDs by megajohn150 & SlvxShybitskyi</sub>
</div>
