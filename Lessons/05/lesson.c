#include "main.h"
#include "lesson.h"
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
extern UART_HandleTypeDef huart2;
extern TIM_HandleTypeDef htim5;
static void say(const char *s){
    HAL_UART_Transmit(&huart2,(uint8_t *)s,strlen(s),100);
}
static void show(const char *key,long value){
    char line[72];
    snprintf(line,sizeof line,"%s=%ld\r\n",key,value);
    say(line);
}

void Lesson_Run(void){
    if(HAL_TIM_PWM_Start(&htim5,TIM_CHANNEL_2)!=HAL_OK)Error_Handler();
    const uint16_t duty[]={100,500,900};
    for(;;){
        for(int i=0;i<3;i++){
            __HAL_TIM_SET_COMPARE(&htim5,TIM_CHANNEL_2,duty[i]);
            show("percent",duty[i]/10);
            HAL_Delay(1500);
        }
    }
}
