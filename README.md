# Automated greenhouse

A small greenhouse controller I built on two breadboards around an ESP32. It reads temperature, humidity, light and soil moisture, waters the plant when the soil is dry, and switches on a grow light when it gets dark. University project, second year.

![The pump starts when the soil sensor leaves the water](images/pump-demo.gif)

I lift the soil sensor out of the glass on the right. The system reads it as dry soil, so the pump starts in the glass on the left and the red light turns on. When the sensor goes back in the water, the pump stops. [Watch the full video](https://spowk.github.io/greenhouse-demo.mp4), or [see the sensor readings on screen](https://spowk.github.io/greenhouse-pump.mp4).

![Block diagram of the system](images/overview.png)

## How it works

Every 2 seconds the ESP32 reads the sensors and decides what to do.

| Part | Job |
| --- | --- |
| DHT22 | temperature and humidity |
| LDR in a voltage divider | light level |
| Capacitive soil sensor | soil moisture |
| 5 V pump, switched by a TIP120 transistor | watering |
| Two LEDs | grow light and watering indicator |

The pump switches on above a soil reading of 2100 (dry) and off below 1700 (wet). The gap between the two values, plus a minimum of 6 seconds in each state, stops the pump from switching on and off all the time. The grow light uses two thresholds in the same way.

![The ESP32 and the pump circuit on the breadboards](images/board.jpg)

![Circuit schematic](images/circuit.png)

## What went wrong, and how I fixed it

- **The pump never stopped.** A ground wire was one breadboard row out, so it connected the wrong pin of the transistor.
- **Then the pump never started.** I had swapped the 1 kΩ and 10 kΩ resistors, so the transistor got about 0.3 V instead of the 1.4 V it needs. One wire was also not making contact.
- **Uploads failed.** The running pump made the USB supply dip. I disconnected it while uploading and lowered the upload speed.

I first blamed the transistor and replaced it, but it was fine. The lesson was to measure before drawing conclusions.

## Limits

It is a prototype for one plant pot. If the soil sensor is disconnected, it can read as dry and leave the pump running, so a maximum pump time is the first thing I would add. I would also give the pump its own power supply and use the ESP32's Wi-Fi to send alerts.

## Run it

Open `greenhouse/greenhouse.ino` in the Arduino IDE, install the "DHT sensor library" by Adafruit, choose your ESP32 board and upload. Readings appear in the Serial Monitor at 115200 baud.
