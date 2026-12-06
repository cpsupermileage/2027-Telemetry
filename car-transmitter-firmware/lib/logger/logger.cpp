#include "logger.h"

char log_buf[LOG_BUFFER_SIZE];

void log(const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);
    size_t len = vsnprintf(log_buf, LOG_BUFFER_SIZE, fmt, args);
    va_end(args);

    Serial.print(log_buf);
    radio_send((u_int8_t *)log_buf, len);
}

void log(const __FlashStringHelper *ifsh)
{
    return log(reinterpret_cast<const char *>(ifsh));
}