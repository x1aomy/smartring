#ifndef DHT11_H
#define DHT11_H

#include <stdint.h>

typedef enum {
    DHT11_OK = 0,
    DHT11_ERR_NO_RESPONSE,
    DHT11_ERR_TIMEOUT,
    DHT11_ERR_CHECKSUM
} DHT11_Status;

typedef struct {
    uint8_t humidity_int;
    uint8_t humidity_dec;
    uint8_t temp_int;
    uint8_t temp_dec;
} DHT11_Data;

DHT11_Status DHT11_Read(DHT11_Data *data);

#endif
