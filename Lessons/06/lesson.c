#include "main.h"
#include "lesson.h"
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
extern UART_HandleTypeDef huart2;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;
static void say(const char *s){
    HAL_UART_Transmit(&huart2,(uint8_t *)s,strlen(s),100);
}
static void show(const char *key,long value){
    char line[72];
    snprintf(line,sizeof line,"%s=%ld\r\n",key,value);
    say(line);
}
static bool edge(uint16_t *capture,uint32_t limit){
    uint32_t start=HAL_GetTick();
    while(!__HAL_TIM_GET_FLAG(&htim3,TIM_FLAG_CC2)){
        if(HAL_GetTick()-start>=limit)return false;
    }
    *capture=(uint16_t)HAL_TIM_ReadCapturedValue(&htim3,TIM_CHANNEL_2);
    return true;
}
void Lesson_Run(void){
    if(HAL_TIM_Base_Start(&htim2)!=HAL_OK ||
       HAL_TIM_IC_Start(&htim3,TIM_CHANNEL_2)!=HAL_OK)Error_Handler();
    for(;;){
        HAL_Delay(100);
        if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_5)){ say("busy\r\n");continue; }
        __HAL_TIM_CLEAR_FLAG(&htim3,TIM_FLAG_CC2|TIM_FLAG_CC2OF);
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_4,GPIO_PIN_SET);
        uint32_t start=__HAL_TIM_GET_COUNTER(&htim2);
        while((uint32_t)(__HAL_TIM_GET_COUNTER(&htim2)-start)<12u){}
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_4,GPIO_PIN_RESET);
        uint16_t a,b;
        if(!edge(&a,4) || !edge(&b,27) || __HAL_TIM_GET_FLAG(&htim3,TIM_FLAG_CC2OF)){
            say("missing or lost edge\r\n");continue;
        }
        uint16_t us=(uint16_t)(b-a);
        unsigned mm=(us*343u+1000u)/2000u;
        if(mm>=20 && mm<=4000)show("mm",mm);
        else say("out of range\r\n");
    }
}
