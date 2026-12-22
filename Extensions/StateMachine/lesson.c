// Revisit lesson 02. PA8 button to GND, PB3 LED output.
// The button must stay low for 30 ms and be released for 30 ms before reuse.
#include "main.h"
#include "lesson.h"
typedef enum {IDLE, CHECK_PRESS, HELD, CHECK_RELEASE} State;
void Lesson_Run(void){
    State state=IDLE;
    uint32_t since=0;
    for(;;){
        uint32_t now=HAL_GetTick();
        int low=HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_8)==GPIO_PIN_RESET;
        switch(state){
            case IDLE:
                if(low){since=now;state=CHECK_PRESS;}
                break;
            case CHECK_PRESS:
                if(!low)state=IDLE;
                else if(now-since>=30){
                    HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_3);
                    state=HELD;
                }
                break;
            case HELD:
                if(!low){since=now;state=CHECK_RELEASE;}
                break;
            case CHECK_RELEASE:
                if(low)state=HELD;
                else if(now-since>=30)state=IDLE;
                break;
        }
        // Other foreground work can run here on every pass.
    }
}
