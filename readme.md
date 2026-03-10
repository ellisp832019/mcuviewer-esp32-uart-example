# MCUViewer + ESP32 UART Example

Example showing how to use **MCUViewer** with an **ESP32 DevKit V1** using the UART Serial Driver.

This allows real-time plotting of variables from firmware, similar to an oscilloscope for embedded systems.

---

# Hardware

ESP32 DevKit V1 (ESP32-WROOM-32)

USB-UART Adapter
FT232 / CP2102 / CH340 compatible

---

# Wiring

UART Adapter → ESP32

TXD → GPIO16 (RX2)
RXD → GPIO17 (TX2)
GND → GND

Do NOT connect VCC.

ESP32 is powered separately via USB.

---

# Serial Ports

Two serial connections are used.

Upload Port
ESP32 USB connection (example COM11)

Debug Port
External USB-UART adapter (example COM16)

---

# Firmware

```cpp
#include <Arduino.h>
#include "serialDriver.h"

HardwareSerial MCUV(2);

float temp = 22.5f;
float humidity = 60.0f;
float soil = 320.0f;

void serialDriverSendData(uint8_t* buf, uint16_t size)
{
    MCUV.write(buf, size);
}

void setup()
{
    Serial.begin(115200);
    MCUV.begin(115200, SERIAL_8N1, 16, 17);

    delay(1000);
}

void loop()
{
    while (MCUV.available() > 0)
    {
        serialDriverReceiveByte((uint8_t)MCUV.read());
    }

    temp += 0.10f;
    humidity += 0.05f;
    soil += 1.0f;

    if (soil > 400.0f)
        soil = 320.0f;

    delay(10);
}
```

---

# MCUViewer Configuration

Debug probe

SERIAL

Serial port

COM16 (example)

Baudrate

115200

Load the compiled ELF file from Arduino build output.

---

# Import Variables

Press

Import variables

MCUViewer will detect:

temp
humidity
soil

---

# Start Sampling

Drag variables to the plot and press Start.

Expected result:

RUNNING
Sampling around 60Hz

Live variable plotting will appear.

---

# Example Use Case

This setup is useful for debugging embedded control systems.

Example signals:

soil_moisture
temperature
humidity
pump_output
fan_speed
control_error

---

# Project Context

This example was created while developing **MicroGrow**, an ESP32-based modular grow automation system.

MCUViewer is used as a real-time debugging dashboard during firmware development.

---

# Resources

MCUViewer Documentation

https://docs.mcuviewer.com/

ESP32 Documentation

https://docs.espressif.com/

## Wiring Diagram

ESP32 DevKit V1 connected to MCUViewer using a USB-UART adapter on UART2.

![ESP32 MCUViewer Wiring](docs/esp32_mcuviewer_uart_wiring.png)

Connections:

TXD → GPIO16 (RX2)  
RXD → GPIO17 (TX2)  
GND → GND