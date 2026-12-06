#include <Arduino.h>
#include "lora.h"
#include "sd-logger.h"
#include "oled.h"

void setup()
{
    Serial.begin(115200);
    delay(1000);
    SD_setup();
    radio_setup();
    oled_setup();

    Serial.println(F("[MAIN] All components initialized\n"));
}

void loop()
{
    // Receive every logged line from the car
    char *msg = radio_receive();
    if (msg == NULL)
        return;

    SD_log(msg);

    // If the line contains motor data, parse the hex bytes and log it in a special way
    if (strncmp("[DATA]: ", msg, 8) == 0)
    {
        // Process data row
        u_int8_t data[sizeof(data_packet)];
        memset(&data, 0, sizeof(data_packet));

        // Decode hex message
        for (int i = 0; i < sizeof(data_packet) * 2; i++)
        {
            char c = msg[8 + i];
            int value = 0;
            if (c >= '0' && c <= '9')
                value = (c - '0');
            else if (c >= 'A' && c <= 'F')
                value = (10 + (c - 'A'));
            else if (c >= 'a' && c <= 'f')
                value = (10 + (c - 'a'));
            else
            {
                Serial.printf("[MAIN] Failed to decode hex in data message (unknown char '%c')\n", c);
                return;
            }

            data[(i / 2)] += value << (((i + 1) % 2) * 4);
        }

        SD_log((data_packet *)data);
    }
}
