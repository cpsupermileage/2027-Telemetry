#include "hall.h"

unsigned long hall_interruptCount = 0;
unsigned long hall_time_now = 0;
unsigned long hall_time_prev = 0;
unsigned long hall_tacho;

// Must keep this function very short and simple because it interrupts the main thread
void hall_isr()
{
    hall_interruptCount++;
    hall_time_now = micros();

    if ((hall_time_now - hall_time_prev) >= HALL_MIN_TRIGGER_TIME)
    {
        hall_tacho++;
    }

    hall_time_prev = hall_time_now;
}

void hall_setup()
{
    // Attaches hall interrupt to pin, RISING also seems to work
    // This will never run the network stack because it runs on core 0, while all this runs on core 1
    attachInterrupt(HALL_PIN, hall_isr, FALLING);
    pinMode(HALL_PIN, INPUT_PULLUP);
    log(F("[HALL] Initialized\n"));
}

unsigned long hall_getTacho()
{
    return hall_tacho;
}
unsigned long hall_getInterruptCount()
{
    return hall_interruptCount;
}