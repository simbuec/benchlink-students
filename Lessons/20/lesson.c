#include "main.h"
#include "lesson.h"
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
extern UART_HandleTypeDef huart2;
extern CRC_HandleTypeDef hcrc;
static void say(const char *s){
    HAL_UART_Transmit(&huart2,(uint8_t *)s,strlen(s),100);
}

void Lesson_Run(void){
    uint32_t word=0x12345678;
    uint32_t a=HAL_CRC_Calculate(&hcrc,&word,1);
    word^=1;
    uint32_t b=HAL_CRC_Calculate(&hcrc,&word,1);
    say(a!=b?"CRC changed\r\n":"check CRC\r\n");
    for(;;)HAL_Delay(1000);
}
