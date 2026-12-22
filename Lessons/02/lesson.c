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
        GPIO_PinState level=HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_8);
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_3,level==GPIO_PIN_RESET?GPIO_PIN_SET:GPIO_PIN_RESET);
        show("active",level==GPIO_PIN_RESET);
        HAL_Delay(100);
    }
}
