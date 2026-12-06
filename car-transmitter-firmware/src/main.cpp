#include <Arduino.h>
#include "vesc.h"
#include "hall.h"
#include "lora.h"
#include "logger.h"

#define MAX_PACKETS_PER_SECOND 20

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

    log(F("===== Finished Setup ====="));
}

unsigned long time_prev = 0;
unsigned long time_now = 0;

void loop()
{
    unsigned long time_start = micros();

    data_packet data = {0};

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

    // Send it all away
    // convert to hex string
    char hex_str[sizeof(data_packet) + 1];
    char *p = hex_str;
    for (int i = 0; i < sizeof(data_packet); i++)
        p += sprintf(p, "%02X", ((unsigned char *)&data)[i]);
    // Log and send over radio
    log("[DATA]: %s\n", hex_str);

    // Wait for next process
    delayMicroseconds((1000 * 1000 / MAX_PACKETS_PER_SECOND) - (micros() - time_start));
}