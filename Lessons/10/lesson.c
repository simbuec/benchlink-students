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
static TIM_HandleTypeDef *timer;
static uint32_t us(void){return __HAL_TIM_GET_COUNTER(timer);}
static inline void wait_us(uint32_t n){uint32_t start=us();while((uint32_t)(us()-start)<n){}}
static inline int pulse(GPIO_TypeDef *p,uint16_t pin,int state,uint32_t limit){
 uint32_t start=us();
 while((int)HAL_GPIO_ReadPin(p,pin)==state){
  if((uint32_t)(us()-start)>=limit)return -1;
 }
 return (int)(us()-start);
}
#include "bl_checks.h"
static void pin(GPIO_TypeDef *p,uint16_t m,int high){HAL_GPIO_WritePin(p,m,high?GPIO_PIN_SET:GPIO_PIN_RESET);}
// Single externally powered DS18B20 on PB10. Protect short critical timing windows.
static void dq(bool high){ pin(GPIOB,GPIO_PIN_10,high); }
static int sample_dq(void){return HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_10);}
static bool ow_reset(void){
    dq(false);wait_us(500);
    uint32_t old=__get_PRIMASK();__disable_irq();
    dq(true);wait_us(68);int present=!sample_dq();
    __set_PRIMASK(old);wait_us(420);
    return present && sample_dq();
}
static void ow_write(uint8_t b){
    for(int i=0;i<8;i++,b>>=1){
        uint32_t old=__get_PRIMASK();__disable_irq();
        dq(false);wait_us((b&1)?5:62);dq(true);
        __set_PRIMASK(old);wait_us((b&1)?64:8);
    }
}
static uint8_t ow_read(void){
    uint8_t b=0;
    for(int i=0;i<8;i++){
        uint32_t old=__get_PRIMASK();__disable_irq();
        dq(false);wait_us(2);dq(true);wait_us(7);
        if(sample_dq())b|=(1u<<i);
        __set_PRIMASK(old);wait_us(56);
    }
    return b;
}
static bool ds18(int *t10){
    if(!ow_reset())return false;
    ow_write(0xcc);ow_write(0x44);HAL_Delay(760);
    if(!ow_reset())return false;
    ow_write(0xcc);ow_write(0xbe);
    uint8_t s[9];
    for(int i=0;i<9;i++)s[i]=ow_read();
    if(bl_crc8(s,8)!=s[8] || s[5]!=0xff)return false;
    int raw=(int16_t)(s[0]|(s[1]<<8));
    if(raw < -880 || raw>2000)return false;
    *t10=(raw*10+(raw>=0?8:-8))/16;
    return true;
}

void Lesson_Run(void){
    timer=&htim2;
    if(HAL_TIM_Base_Start(timer)!=HAL_OK)Error_Handler();
    for(;;){
        HAL_Delay(2100);
        int t;
        if(ds18(&t))show("t10",t);
        else say("sensor error\r\n");
    }
}
