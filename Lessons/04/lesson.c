#include "main.h"
#include "lesson.h"
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
extern UART_HandleTypeDef huart2;
extern TIM_HandleTypeDef htim2;
static void say(const char *s){
    HAL_UART_Transmit(&huart2,(uint8_t *)s,strlen(s),100);
}
static void show(const char *key,long value){
    char line[72];
    snprintf(line,sizeof line,"%s=%ld\r\n",key,value);
    say(line);
}

void Lesson_Run(void){
    if(HAL_TIM_Base_Start(&htim2)!=HAL_OK)Error_Handler();
    uint32_t last=__HAL_TIM_GET_COUNTER(&htim2);
    uint32_t deadline=HAL_GetTick();
    for(;;){
        uint32_t now=__HAL_TIM_GET_COUNTER(&htim2);
        if(now-last>=250000u){
            last=now;
            HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_3);
        }
        if(HAL_GetTick()-deadline>=1000u){
            deadline=HAL_GetTick();
            show("counter",now%10000000u);
        }
    }
}
