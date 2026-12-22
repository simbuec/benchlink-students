#include "main.h"
#include "lesson.h"
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
extern UART_HandleTypeDef huart2;
extern UART_HandleTypeDef huart1;
static void say(const char *s){
    HAL_UART_Transmit(&huart2,(uint8_t *)s,strlen(s),100);
}
static void show(const char *key,long value){
    char line[72];
    snprintf(line,sizeof line,"%s=%ld\r\n",key,value);
    say(line);
}

void Lesson_Run(void){
    for(uint8_t token=1;;token++){
        uint8_t answer=0;
        if(HAL_UART_Transmit(&huart1,&token,1,50)==HAL_OK &&
           HAL_UART_Receive(&huart1,&answer,1,200)==HAL_OK && answer==token)
            show("echo",answer);
        else say("echo failed\r\n");
        HAL_Delay(1000);
    }
}
