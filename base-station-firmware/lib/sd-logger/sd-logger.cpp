#include "sd-logger.h"

SPIClass SD_SPIHandle(HSPI);

int file_index = 0;

void SD_setup()
{
    // initialize the SD card
    Serial.print(F("[SD] Initializing ... "));

    // Initialize the second SPI for use with the SD card
    SD_SPIHandle.begin(SDCARD_SCLK, SDCARD_MISO, SDCARD_MOSI);

    if (!SD.begin(SDCARD_CS, SD_SPIHandle))
    {
        Serial.println("Card Mount Failed");
        return;
    }
    uint8_t cardType = SD.cardType();

    if (cardType == CARD_NONE)
    {
        Serial.println("No SD card attached");
        return;
    }

    Serial.print("SD Card Type: ");
    if (cardType == CARD_MMC)
    {
        Serial.println("MMC");
    }
    else if (cardType == CARD_SD)
    {
        Serial.println("SDSC");
    }
    else if (cardType == CARD_SDHC)
    {
        Serial.println("SDHC");
    }
    else
    {
        Serial.println("UNKNOWN");
    }

    if (!SD.exists("/index"))
    {
        Serial.println("[SD] index file dosen't exist");
        file_index = 0;
    }
    else
    {
        File f = SD.open("/index", FILE_READ);
        f.readBytes((char *)&file_index, sizeof(int));
        f.close();

        Serial.print("[SD] Read from index file ");
        Serial.println(file_index);
    }

    file_index++;

    File f = SD.open("/index", FILE_WRITE);
    f.write((uint8_t *)&file_index, sizeof(int));
    f.close();

    Serial.print("[SD] Set Index file to ");
    Serial.println(file_index);

    if (!SD.exists("/logs"))
    {
        if (SD.mkdir("/logs"))
            Serial.println("[SD] Created dir /logs");
        else
            Serial.println("[SD] Error: Failed to create dir /logs");
    }
    if (!SD.exists("/data"))
    {
        if (SD.mkdir("/data"))
            Serial.println("[SD] Created dir /data");
        else
            Serial.println("[SD] Error: Failed to create dir /data");
    }
}

void SD_log(char *data)
{
    char buf[17];
    sprintf(buf, "/logs/%06d.txt", file_index);
    File f = SD.open(buf, FILE_APPEND);
    f.print(data);
    f.close();

    Serial.printf("[SD] Logged msg to file %s\n", buf);
}

void SD_log(data_packet *data)
{
    char buf[17];
    sprintf(buf, "/data/%06d.csv", file_index);
    File f = SD.open(buf, FILE_APPEND);
    f.print(data->tempMOSFET);
    f.print(",");
    f.print(data->tempMotor);
    f.print(",");
    f.print(data->motorCurrent);
    f.print(",");
    f.print(data->inputCurrent);
    f.print(",");
    f.print(data->dutyCycle);
    f.print(",");
    f.print(data->volts);
    f.print(",");
    f.print(data->wattHours);
    f.print(",");
    f.print(data->error);
    f.print(",");
    f.print(data->tacho);
    f.print(",");
    f.print(data->pdbVolts);
    f.print(",");
    f.print(data->pdbCurrent);
    f.print("\n");
    f.close();

    Serial.printf("[SD] Logged data to file %s\n", buf);
}
