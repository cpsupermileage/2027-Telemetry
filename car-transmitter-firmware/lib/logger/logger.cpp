#include "logger.h"

char buf[LOG_BUFFER_SIZE];

void log(const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);
    size_t len = snprintf(buf, LOG_BUFFER_SIZE, fmt, args);
    va_end(args);

    Serial.print(buf);
    radio_send((u_int8_t *)buf, len);
}

void log(const __FlashStringHelper *ifsh)
{
    return log(reinterpret_cast<const char *>(ifsh));
}