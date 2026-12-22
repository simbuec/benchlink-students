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

void Lesson_Run(void){
    volatile const uint32_t *table=(volatile const uint32_t *)FLASH_BASE;
    char s[80];
    snprintf(s,sizeof s,"MSP=%08lX reset=%08lX\r\n",(unsigned long)table[0],(unsigned long)table[1]);
    say(s);
    for(;;)HAL_Delay(1000);
}
