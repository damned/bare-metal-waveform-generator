

#define PERIPH_BASE             (0x40000000UL)
#define AHB1_PERIPH_OFFSET      (0x00020000UL)
#define AHB1_PERIPH_BASE        (PERIPH_BASE + AHB1_PERIPH_OFFSET)

#define GPIOG_OFFSET            (0x00021800UL)
#define GPIOG_BASE              (PERIPH_BASE + GPIOG_OFFSET)

#define RCC_OFFSET              (0x00023800UL)
#define RCC_BASE                (PERIPH_BASE + RCC_OFFSET)

#define AHB1_ENABLE_R_OFFSET    (0x00000030UL)
#define AHB1_ENABLE_R           (*(volatile unsigned int *)(RCC_BASE + AHB1_ENABLE_R_OFFSET))

#define MODE_R_OFFSET           (0x00000000UL)
#define GPIOG_MODE_R            (*(volatile unsigned int *)(GPIOG_BASE + MODE_R_OFFSET))

#define OUTPUT_DATA_R_OFFSET    (0x00000014UL)
#define GPIOG_OUTPUT_DATA_R     (*(volatile unsigned int *)(GPIOG_BASE + OUTPUT_DATA_R_OFFSET))

#define GPIOG_ENABLE            (0x00000040UL)

#define LED_PIN                 13
#define LED_PIN_SELECTOR        (1 << LED_PIN)
#define GPIOG_LED_PIN_MODE      (LED_PIN * 2)

unsigned int blink_delay_count = 99999;

int main(void)
{
    // enable AHB1 bus access to GPIO G
    AHB1_ENABLE_R |= GPIOG_ENABLE;

    // set led pint mode as output (0x10)
    GPIOG_MODE_R |= (1 << GPIOG_LED_PIN_MODE);        // bit 26 -> 1
    GPIOG_MODE_R &= ~(1 << (GPIOG_LED_PIN_MODE + 1)); // bit 27 -> 0

    /* Loop forever */
    for(;;) {
        GPIOG_OUTPUT_DATA_R ^= LED_PIN_SELECTOR;      // toggle LED pin
        for (int i = 0; i < blink_delay_count; i++);
    }
}
