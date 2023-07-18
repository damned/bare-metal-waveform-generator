
#include "stm32f429xx.h"

#define LED_PIN_ORDINAL         13
#define LED_PIN_SELECTOR        (1 << LED_PIN_ORDINAL)
#define GPIOG_LED_PIN_MODE      (LED_PIN_ORDINAL * 2)

unsigned int blink_delay_count = 499999;

int main(void)
{
    // enable AHB1 bus access to GPIO G
    RCC_TypeDef *p_rcc = (RCC_TypeDef *)RCC_BASE;
    p_rcc->AHB1ENR |= RCC_AHB1ENR_GPIOGEN;

    // set led gpio mode as output (0x10)
    GPIO_TypeDef *p_GPIOG = (GPIO_TypeDef *)GPIOG_BASE;
    p_GPIOG->MODER |= (1 << GPIOG_LED_PIN_MODE);        // bit 26 -> 1
    p_GPIOG->MODER &= ~(1 << (GPIOG_LED_PIN_MODE + 1)); // bit 27 -> 0

    /* Loop forever */
    for(;;) {
        p_GPIOG->ODR ^= LED_PIN_SELECTOR;      // toggle LED pin
        for (int i = 0; i < blink_delay_count; i++);
    }
}
