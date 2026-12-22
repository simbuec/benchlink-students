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
static void show(const char *key,long value){
    char line[72];
    snprintf(line,sizeof line,"%s=%ld\r\n",key,value);
    say(line);
}
static volatile uint8_t head,tail,ring[32],failed;
static volatile uint32_t dropped;
static uint8_t incoming;
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *u){
    if(u!=&huart2)return;
    uint8_t next=(head+1u)&31u;
    if(next==tail)dropped++;
    else {ring[head]=incoming;head=next;}
    if(HAL_UART_Receive_IT(u,&incoming,1)!=HAL_OK)failed=1;
}
void HAL_UART_ErrorCallback(UART_HandleTypeDef *u){if(u==&huart2)failed=1;}
void Lesson_Run(void){
    if(HAL_UART_Receive_IT(&huart2,&incoming,1)!=HAL_OK)Error_Handler();
    for(;;){
        if(failed){say("RX stopped, reset\r\n");for(;;){}}
        if(tail!=head){
            uint8_t c=ring[tail];
            tail=(tail+1u)&31u;
            show("byte",c);
            if(dropped)show("drops",dropped);
        }
    }
}
