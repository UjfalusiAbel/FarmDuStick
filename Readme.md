# DIY Joystick Controller for Farming Simulator

A simple, affordable, and customizable joystick controller designed primarily for **Farming Simulator**, with compatibility for most games via Steam.

This project is built to run on **ESP32** or **Arduino** development boards, and has been tested successfully on the **ESP32 S3 Nano**.

---

- Designed for Farming Simulator gameplay
- Compatible with most games through Steam
- Runs on ESP32 or Arduino boards
- Minimal and inexpensive components
- Easy to build and customize
- Linux support with virtual Xbox controller emulation

---

## Hardware Requirements

- ESP32 or Arduino development board  
  *(Tested on ESP32 S3 Nano)*
- Basic electronic components (see Docs for full list)
- Joystick module(s)
- Connecting wires

For a complete list of components and wiring details, check the **Docs** folder.

---

## Project Structure

├── Docs/ - Build instructions and component details

├── src/ - Firmware for ESP32 / Arduino

└── scripts/ - Virtual Xbox controller script (Linux)

---

## Getting Started

### 1. Build the Hardware

Follow the instructions provided in the **Docs/** folder to assemble the controller.

---

### 2. Flash the Firmware

Upload the code from the `src/` folder to your ESP32 or Arduino board using your preferred development environment.

---

### 3. Run the Virtual Joystick (Linux Only)

After flashing the firmware, run the Python script to create a virtual Xbox controller:

```bash
python3 scripts/virtual_joystick.py
