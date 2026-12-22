#include "main.h"
#include "lesson.h"
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
extern UART_HandleTypeDef huart2;
extern RTC_HandleTypeDef hrtc;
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
        RTC_TimeTypeDef t;
        RTC_DateTypeDef d;
        if(HAL_RTC_GetTime(&hrtc,&t,RTC_FORMAT_BIN)!=HAL_OK ||
           HAL_RTC_GetDate(&hrtc,&d,RTC_FORMAT_BIN)!=HAL_OK)Error_Handler();
        show("seconds",t.Seconds);
        HAL_Delay(1000);
    }
}
