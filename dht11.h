#ifndef DHT11_H
#define DHT11_H

//#include "stm32f1xx.h"
//#include "stm32f2xx.h"
#include "stm32f4xx.h"
#include <stdint.h>

typedef enum
{
    DHT11_OK = 0,
    DHT11_ERROR_TIMEOUT,
    DHT11_ERROR_CHECKSUM
} DHT11_Status_t;

typedef struct
{
    uint8_t humidity;
    uint8_t temperature;
} DHT11_Data_t;

typedef struct
{
    GPIO_TypeDef *GPIOx;
    uint8_t Pin;
} DHT11_Handle_t;

void DHT11_Init(DHT11_Handle_t *dht11, GPIO_TypeDef *GPIOx, uint8_t Pin);

DHT11_Status_t DHT11_Read(DHT11_Handle_t *dht11, DHT11_Data_t *data);

#endif
