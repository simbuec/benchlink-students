#pragma once
#include "main.h"
#include <stdbool.h>
bool Light_Read(I2C_HandleTypeDef *bus,uint16_t *lux);
