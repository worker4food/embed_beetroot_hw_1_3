# PlatformIO Project

```bash
$ pio --version
PlatformIO Core, version 6.1.19
```

## Hardware

* **Board:** ESP32-S3-N16-R8
* **Flash:** 16 MB
* **PSRAM:** 8 MB

### Schematics

**Blue+Red+Blue (BRB)**
```text
        +-- [A(+) Blue LED K(-)] --+
pin7 ---+                          +-- [ 220 Ohm ] -- GND
        +-- [A(+) Blue LED K(-)] --+
        |
        +-- [K(-) Red LED  A(+)] ----- [ 220 Ohm ] -- +3.3V
```

**3 white LEDs (Trio)**
```text
pin09 --+-- [A(+) White LED K(-)] -- [ 220 Ohm ] -- GND
pin10 --+-- [A(+) White LED K(-)] -- [ 220 Ohm ] -- GND
pin11 --+-- [A(+) White LED K(-)] -- [ 220 Ohm ] -- GND
```

## Commands

* **Build:** `pio run`
* **Clean:** `pio run -t clean`
* **Upload:** `pio run -t upload`
* **Monitor:** `pio device monitor`
* **Upload & Monitor:** `pio run -t upload --t monitor`
