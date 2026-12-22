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

void Lesson_Run(void){
    for(;;){
        show("HCLK",HAL_RCC_GetHCLKFreq());
        show("PCLK1",HAL_RCC_GetPCLK1Freq());
        show("PCLK2",HAL_RCC_GetPCLK2Freq());
        HAL_Delay(1000);
    }
}
