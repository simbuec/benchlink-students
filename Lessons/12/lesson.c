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
static void show(const char *key,long value){
    char line[72];
    snprintf(line,sizeof line,"%s=%ld\r\n",key,value);
    say(line);
}

void Lesson_Run(void){
    for(;;){
        say("scan in decimal\r\n");
        for(int a=8;a<=119;a++)
            if(HAL_I2C_IsDeviceReady(&hi2c1,a<<1,2,10)==HAL_OK)show("address",a);
        HAL_Delay(3000);
    }
}
