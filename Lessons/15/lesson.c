#include "main.h"
#include "lesson.h"
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
extern UART_HandleTypeDef huart2;
extern I2C_HandleTypeDef hi2c1;
static void say(const char *s){
    HAL_UART_Transmit(&huart2,(uint8_t *)s,strlen(s),100);
}
static void show(const char *key,long value){
    char line[72];
    snprintf(line,sizeof line,"%s=%ld\r\n",key,value);
    say(line);
}
static void send(uint8_t *buf,int n){
    if(HAL_I2C_Master_Transmit(&hi2c1,0x3c<<1,buf,n,100)!=HAL_OK){
        say("OLED error\r\n");Error_Handler();
    }
}
void Lesson_Run(void){
    uint8_t init[]={0,0xae,0xd5,0x80,0xa8,63,0xd3,0,0x40,0x8d,0x14,
        0x20,0,0xa1,0xc8,0xda,0x12,0x81,0x60,0xd9,0xf1,0xdb,0x40,0xa4,0xa6,0xaf};
    send(init,sizeof init);
    for(int bar=0;;bar=(bar+16)%144){
        uint8_t window[]={0,0x21,0,127,0x22,0,7};
        uint8_t row[129]={0x40};
        memset(row+1,0xff,bar);
        send(window,sizeof window);
        for(int p=0;p<8;p++)send(row,sizeof row);
        show("columns",bar);
        HAL_Delay(400);
    }
}
