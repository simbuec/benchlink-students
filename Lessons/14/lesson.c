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
#include "light.h"
void Lesson_Run(void){
    for(;;){
        uint16_t lx;
        if(Light_Read(&hi2c1,&lx))show("lux",lx);
        else say("light error\r\n");
        HAL_Delay(1000);
    }
}
