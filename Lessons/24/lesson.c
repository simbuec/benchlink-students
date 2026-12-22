#include "main.h"
#include "cmsis_os2.h"
#include "lesson.h"
extern UART_HandleTypeDef huart2;
static osMessageQueueId_t queue;
static void producer(void *arg){
    (void)arg;
    uint8_t i=0;
    for(;;){
        if(osMessageQueuePut(queue,&i,0,0)==osOK)i++;
        osDelay(500);
    }
}
// Call ONCE from StartDefaultTask after the scheduler has started.
void Lesson_Run(void){
    queue=osMessageQueueNew(4,sizeof(uint8_t),NULL);
    if(!queue || !osThreadNew(producer,NULL,NULL))Error_Handler();
    for(;;){
        uint8_t count;
        if(osMessageQueueGet(queue,&count,NULL,osWaitForever)==osOK){
            uint8_t line[]={'0'+count%10,'\r','\n'};
            HAL_UART_Transmit(&huart2,line,sizeof line,100);
        }
    }
}
