#ifndef LORA_H_
#define LORA_H_

#include <RadioLib.h>
#include "common.h"

#define SYNC_WORD 0xB4

void radio_setup();
void radio_send(const uint8_t *data, size_t len);

#endif