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
static bool dht(int16_t *temp,int16_t *rh){
 uint8_t b[5]={0};
 HAL_GPIO_WritePin(GPIOB,GPIO_PIN_10,GPIO_PIN_RESET);HAL_Delay(20);
 HAL_GPIO_WritePin(GPIOB,GPIO_PIN_10,GPIO_PIN_SET);
 if(pulse(GPIOB,GPIO_PIN_10,1,120)<0||pulse(GPIOB,GPIO_PIN_10,0,130)<0||
    pulse(GPIOB,GPIO_PIN_10,1,130)<0)return false;
 for(int i=0;i<40;i++){
  if(pulse(GPIOB,GPIO_PIN_10,0,100)<0)return false;
  int t=pulse(GPIOB,GPIO_PIN_10,1,120);
  if(t<12)return false;
  b[i/8]=(uint8_t)((b[i/8]<<1)|(t>48));
 }
 if((uint8_t)(b[0]+b[1]+b[2]+b[3])!=b[4]||b[0]>100||b[2]>50||b[1]>9||b[3]>9)return false;
 *temp=b[2]*10+b[3];*rh=b[0]*10+b[1];
 return *rh<=1000 && *temp<=500;
}

void Lesson_Run(void){
    timer=&htim2;
    if(HAL_TIM_Base_Start(timer)!=HAL_OK)Error_Handler();
    for(;;){
        HAL_Delay(2100);
        int16_t t,h;
        if(dht(&t,&h)){show("t10",t);show("rh10",h);}
        else say("sensor error\r\n");
    }
}
