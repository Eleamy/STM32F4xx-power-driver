#include "gpio.h"
#include "nvic.h"
#include "terminal.h"
#include "timer.h"
#include "pwr.h"

void timer_callback(void)
{
    terminal_println("up and running \r");
}
void (*callback_ptr)(void) = timer_callback;

uint32 main(void)
{

    /* setup GPIO pins */ 
    gpio_setup_pin(GPIOA, pin_9, high_speed, alternate_function, push_pull, no_pull);  // set as alternate function for USART
    gpio_setup_pin(GPIOA, pin_10, high_speed, alternate_function, push_pull, no_pull); // set as alternate function for USART
    gpio_setup_AF(GPIOA, pin_9, AF7);  // UART protocol TX pin(RS232)
    gpio_setup_AF(GPIOA, pin_10, AF7); // UART protocol RX pin(RS232)

    terminal_init();

    /* timer initialzation process*/
    TimerInitStruct initStruct;
    initStruct.frequency = 1000;
    initStruct.auto_reload_value = 1000;
    initStruct.direction = tim_up_count;
    initStruct.channel = tim_channel_1;
    initStruct.repetitions = 0;


    timer_init (TIM2, &initStruct);
    timer_enable_interrupt(TIM2);
    timer_start(TIM2);

    /* pre-application loop setup */
    terminal_println("sleeping _____\r");
    mcu_sleep();                                // putting mcu sleep mode 
    terminal_println("continued ____\r");
    

    /* application loop */
    while (1)
    {
    }
}