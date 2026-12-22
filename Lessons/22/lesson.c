#include "main.h"
#include "lesson.h"
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
extern UART_HandleTypeDef huart2;
extern IWDG_HandleTypeDef hiwdg;
static void say(const char *s){
    HAL_UART_Transmit(&huart2,(uint8_t *)s,strlen(s),100);
}

void Lesson_Run(void){
    say(__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST)?"watchdog reset\r\n":"start\r\n");
    __HAL_RCC_CLEAR_RESET_FLAGS();
    for(int i=0;i<10;i++){
        HAL_IWDG_Refresh(&hiwdg);
        HAL_Delay(200);
    }
    say("refresh stopped\r\n");
    for(;;){}
}
