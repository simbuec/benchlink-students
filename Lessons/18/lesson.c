#include "main.h"
#include "lesson.h"
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
extern UART_HandleTypeDef huart2;
extern I2C_HandleTypeDef hi2c1;
static void say(const char *s){
    HAL_UART_Transmit(&huart2,(uint8_t *)s,strlen(s),100);
}

void Lesson_Run(void){
    uint8_t val=0x42,back=0;
    if(HAL_I2C_Mem_Write(&hi2c1,0x50<<1,0,I2C_MEMADD_SIZE_8BIT,&val,1,50)==HAL_OK &&
       HAL_I2C_IsDeviceReady(&hi2c1,0x50<<1,20,10)==HAL_OK &&
       HAL_I2C_Mem_Read(&hi2c1,0x50<<1,0,I2C_MEMADD_SIZE_8BIT,&back,1,50)==HAL_OK && back==val)
        say("EEPROM readback OK\r\n");
    else say("EEPROM failed\r\n");
    for(;;)HAL_Delay(1000);
}
