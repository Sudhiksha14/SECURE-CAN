#ifndef DHT_H
#define DHT_H

#include "stm32f1xx_hal.h"

void DHT_Init(void);
uint8_t DHT_Read(uint8_t *temperature, uint8_t *humidity);

#endif
