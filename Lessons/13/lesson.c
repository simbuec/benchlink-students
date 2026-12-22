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
    for(uint8_t seq=1;;seq++){
        uint8_t data[]={0x41,seq};
        HAL_StatusTypeDef st=HAL_I2C_Master_Transmit(&hi2c1,0x42<<1,data,2,100);
        if(st==HAL_OK)show("sent",seq);
        else say("no ACK\r\n");
        HAL_Delay(1000);
    }
}
