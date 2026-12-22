#include "main.h"
#include "lesson.h"
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
extern UART_HandleTypeDef huart2;
extern SPI_HandleTypeDef hspi2;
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
        uint8_t tx[4]={0xa5,seq,0,0},rx[4]={0};
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_12,GPIO_PIN_RESET);
        HAL_StatusTypeDef st=HAL_SPI_TransmitReceive(&hspi2,tx,rx,4,50);
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_12,GPIO_PIN_SET);
        if(st==HAL_OK && rx[0]==0x5a)show("peer counter",rx[1]);
        else say("peer not ready\r\n");
        HAL_Delay(1000);
    }
}
