#include <Arduino.h>
#include "vesc.h"
#include "hall.h"
#include "lora.h"
#include "logger.h"

#define MAX_PACKETS_PER_SECOND 20

const char *hex = "0123456789ABCDEF";

void setup()
{
    Serial.begin(115200);

    delay(1000);

    radio_setup(); // Set up radio first so other errors will be logged over lora
    delay(500);
    vesc_setup();
    hall_setup();

    pinMode(LED_BUILTIN, OUTPUT);
    digitalWrite(LED_BUILTIN, HIGH); // LOW turns the light on, HIGH turns it off

    log(F("===== Finished Setup =====\n"));
}

void loop()
{
    unsigned long time_start = millis();

    data_packet data;
    memset(&data, 0, sizeof(data_packet));

    // Get vesc values
    boolean vesc_success = vesc_populate(&data);
    digitalWrite(LED_BUILTIN, vesc_success ? LOW : HIGH); // LOW turns the light on, HIGH turns it off
    // Light being on means we are successfully getting vesc data

    // Get hall effect sensor data
#ifdef TACHO_FROM_HALL
    data.tacho = hall_getTacho();
#endif

    // TODO get joulemeter values

    // TODO update bluetooth

    if (true) // If anything succeeds
    {
        // Send it all away
        // convert to hex string (2 chars per byte plus ending \0)
        char hex_str[sizeof(data_packet) * 2 + 1];
        char *pout = hex_str;
        u_int8_t *pin = (u_int8_t *)&data;
        for (int i = 0; i < sizeof(data_packet); i++)
        {
            *pout++ = hex[(*pin >> 4) & 0xF];
            *pout++ = hex[(*pin++) & 0xF];
        }
        *pout = 0;
        // Log and send over radio
        log("[DATA] %s\n", hex_str);
    }

    // Wait to do the next packet
    while (millis() - time_start < 1000 / MAX_PACKETS_PER_SECOND)
        ;

    return;
}