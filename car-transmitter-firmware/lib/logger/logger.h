#ifndef LOGGER_H
#define LOGGER_H

#include <Arduino.h>
#include "lora.h"

#define LOG_BUFFER_SIZE 256 // Limited by the max LORA packet size

void log(const char *fmt, ...);
void log(const __FlashStringHelper *ifsh);

#endif