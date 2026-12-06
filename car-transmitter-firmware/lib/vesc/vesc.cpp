#include "vesc.h"

VescUart conn; // object that will recive all the values from vesc

void vesc_setup()
{
    log(F("[VESC] Initializing...\n"));

    conn.setSerialPort(&Serial1);

#ifdef VESC_AUTO_TX_RX
    log("[VESC] Automatically configuring serial... (max attempts: %d)\n", VESC_AUTO_MAX_ATTEMPTS);
    boolean hasReceived = false;
    int attempt = 0;
    while (!hasReceived && attempt < VESC_AUTO_MAX_ATTEMPTS)
    {
        // Use the least significant bit (a & 0b01) to determine if its switched, and the next bit for if its inverses (a >> 1)
        Serial1.begin(VESC_BAUD_RATE, SERIAL_8N1, attempt & 0b01 ? TX : RX, attempt & 0b01 ? RX : TX, attempt >> 1);
        // Attempt to get fw version, timeouts after 100ms (defined by _TIMEOUT or in VescUart class constructor)
        hasReceived == conn.getFWversion();
        log("[VESC] RX/TX attempt: %d switch: %d invert: %s success: %d \n", attempt, attempt & 0b01, attempt >> 1, hasReceived);
    }
    if (!hasReceived)
    {
        log("[VESC] ERROR: Could not automatically determine serial configuration. Falling back to switch: %d invert: %d\n", VESC_SWITCH_TX_RX, VESC_INVERT_TX_RX);
        Serial1.begin(VESC_BAUD_RATE, SERIAL_8N1, VESC_SWITCH_TX_RX ? TX : RX, VESC_SWITCH_TX_RX ? RX : TX, VESC_INVERT_TX_RX);
    }
#else

    Serial1.begin(VESC_BAUD_RATE, SERIAL_8N1, VESC_SWITCH_TX_RX ? TX : RX, VESC_SWITCH_TX_RX ? RX : TX, VESC_INVERT_TX_RX);

#endif

    log(F("[VESC] Serial initialized!\n"));
    bool gotFWVersion = conn.getFWversion();
    if (gotFWVersion)
        log("[VESC] Firmware Version: %d.%d\n", conn.fw_version.major, conn.fw_version.minor);
    else
        log(F("[VESC] ERROR: Could not receive firmware version\n"));
}

boolean vesc_populate(data_packet *data)
{
    if (!conn.getVescValues())
    {
        log(F("[VESC] Error: failed to receive vesc values\n"));
        return false;
    }

    data->tempMOSFET = conn.data.tempMosfet;
    data->tempMotor = conn.data.tempMotor;
    data->motorCurrent = conn.data.avgMotorCurrent;
    data->inputCurrent = conn.data.avgInputCurrent;
    data->dutyCycle = conn.data.dutyCycleNow;
    data->volts = conn.data.inpVoltage;
    data->wattHours = conn.data.wattHours;
    data->error = conn.data.error;
    // May get overwritten by hall effect later
    data->tacho = conn.data.tachometerAbs;

    return true;
}
