# ShiftGrid

A small technical project to experiment more with expanding output pins using the 74HC595 Serial in Parallel out Shift Register.

This example here uses the <a href="https://github.com/tiagorosolen/EasyShiftout">EasyShiftout</a> library to drive 3 registers and a total of 24 OUTPUT pins out of 3 microcontroller pins - all controlled by a webpage hosted by the ESP32 on the local network

---

## Circuit Design:

### 3D View of PCB (Modules board):

![](./View/3d_modules.png)

### 3D View of PCB (SMD board):

![](./View/3d1.png)
![](./View/3d2.png)

### NOTE:

Circuit diagram and PCB footprint in 1:1 size available in `./View` and all PCB gerbers are available in `./production`

---

## Software Dependencies:

- <a href="https://github.com/tiagorosolen/EasyShiftout">EasyShiftout Library</a>
- <a href="https://github.com/arduino-libraries/WiFi">Wifi (Built in)</a>
- <a href="https://github.com/espressif/arduino-esp32/blob/master/libraries/WebServer/src/WebServer.h">WebServer (Built In)</a>


> [!NOTE]
> The EasyShiftout Library does not support adding of custom pins, please modify the file `.../Arduino/libraries/EasyShiftout/src/EasyShiftout.h` at line 64. Also please note I am not the orignal creator of this library

 ---

## Bill of Materials:

ONLY PROVIDED FOR THE MODULES BOARD NOT THE SMD BOARD

| Part | Qunatity |
| ---- | -------- |
| ESP32 Dev board | 1 |
| 74HC595 Shift Register | 3 |
| LEDs (any Color) | 24 |
| Resistors 330 ohm | 24 |

