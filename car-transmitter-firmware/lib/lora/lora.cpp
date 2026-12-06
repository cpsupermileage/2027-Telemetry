// Based off https://github.com/radiolib-org/RadioBoards/blob/main/examples/RadioLib_Simple/RadioLib_Simple.ino
#include <lora.h>

// create a new RadioLib module
// "Radio" will be set to the correct module type,
// and "RadioModule" will have the correct pins
SX1262 radio = new Module(RADIO_CS_PIN, RADIO_DIO1_PIN, RADIO_RST_PIN, RADIO_BUSY_PIN);

#define SMV_SYNC_WORD 0xB4
#define SEND_TIMEOUT 100 * 1000; // In microns

// save transmission states between loops
int transmissionState = RADIOLIB_ERR_NONE;

// flag to indicate that a packet was sent, defaults to true because we want to make sure no transmission is in progress to start another one
volatile bool transmittedFlag = true;

// this function is called when a complete packet
// is transmitted by the module
// IMPORTANT: this function MUST be 'void' type
//            and MUST NOT have any arguments!
#if defined(ESP8266) || defined(ESP32)
ICACHE_RAM_ATTR
#endif
void setFlag(void)
{
    // we sent a packet, set the flag
    transmittedFlag = true;
}

void radio_setup()
{
    // initialize the radio
    Serial.print(F("[LORA] Initializing ... "));
    SPI.begin(RADIO_SCLK_PIN, RADIO_MISO_PIN, RADIO_MOSI_PIN);
    // Values based on Long Fast from https://meshtastic.org/docs/overview/radio-settings/
    int state = radio.begin(915.0F, 250.0F, 11U, 5U, SYNC_WORD, 22);
    if (state == RADIOLIB_ERR_NONE)
    {
        Serial.println(F("success!"));
    }
    else
    {
        Serial.print(F("failed, code "));
        Serial.println(state);
        while (true)
            ;
    }

    // set the function that will be called
    // when packet transmission is finished
    radio.setIrqAction(setFlag);
}

// Non-blocking
// NOT using the log() function in here because that sends logs over lora and would cause a loop
void radio_send(const uint8_t *data, size_t len)
{
    // Checking the previous transmission, if it was been sent
    long long time = micros() + SEND_TIMEOUT;
    while (!transmittedFlag)
    {
        if (micros() > time)
        {
            Serial.println(F("[LORA] Error: timeout on previous transmission"));
            return;
        }
    };

    // reset flag and log any errors
    transmittedFlag = false;
    radio.finishTransmit();
    if (transmissionState != RADIOLIB_ERR_NONE)
    {
        // some other error occurred
        Serial.print(F("[LORA] Error: failed, code "));
        Serial.println(transmissionState);
    }

    Serial.println(F("[LORA] transmitting... "));

    transmissionState = radio.startTransmit(data, len, 0);
    // We do not know the status of the transmission until the transmitFlag is set to true
}
