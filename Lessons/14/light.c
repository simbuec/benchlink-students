#include "light.h"
bool Light_Read(I2C_HandleTypeDef *bus,uint16_t *lux){
    uint8_t mode=0x10,b[2];
    if(!bus || !lux || HAL_I2C_Master_Transmit(bus,0x23<<1,&mode,1,50)!=HAL_OK)return false;
    HAL_Delay(185);
    if(HAL_I2C_Master_Receive(bus,0x23<<1,b,2,50)!=HAL_OK)return false;
    *lux=((b[0]<<8)|b[1])*5u/6u;
    return true;
}
