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
    MCUV.begin(115200, SERIAL_8N1, 16, 17);   // RX2, TX2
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