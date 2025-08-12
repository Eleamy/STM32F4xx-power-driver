#include "interrupts.h"
#include "nvic.h"
#include "usart.h"
#include "timer.h"

extern void (*callback_ptr)(void);

void TIM1_UP_TIM10_IRQHandler(void)
{


}

void TIM2_IRQHandler(void)
{
    CLEAR_BIT(TIM2->SR, TIM_SR_UIF);  // clear update flag
    callback_ptr();
}

void TIM3_IRQHandler(void)
{
    

}