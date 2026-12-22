#include "main.h"
#include "lesson.h"
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
extern UART_HandleTypeDef huart2;
extern ADC_HandleTypeDef hadc1;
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
        if(HAL_ADC_Start(&hadc1)==HAL_OK && HAL_ADC_PollForConversion(&hadc1,20)==HAL_OK){
            uint32_t a=HAL_ADC_GetValue(&hadc1);
            show("counts",a);
            show("mV",(a*3300+2047)/4095);
        }else say("ADC timeout\r\n");
        HAL_ADC_Stop(&hadc1);
        HAL_Delay(500);
    }
}
