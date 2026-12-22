#include "main.h"
#include "lesson.h"
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
extern UART_HandleTypeDef huart2;
static void say(const char *s){
    HAL_UART_Transmit(&huart2,(uint8_t *)s,strlen(s),100);
}
static uint8_t rx[4];
static volatile uint8_t done;
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *u){if(u==&huart2)done=1;}
void Lesson_Run(void){
    for(;;){
        done=0;
        if(HAL_UART_Receive_DMA(&huart2,rx,4)!=HAL_OK)Error_Handler();
        say("send four bytes\r\n");
        uint32_t start=HAL_GetTick();
        while(!done && HAL_GetTick()-start<10000u){}
        if(!done){HAL_UART_AbortReceive(&huart2);say("timeout\r\n");continue;}
        HAL_UART_Transmit(&huart2,rx,4,100);
        say("\r\n");
    }
}
