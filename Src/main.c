/********************************************************************
 *  Filename    : main.c                                            *
 *                                                                  *
 *  Overview    : Initialisation and main loop for flashing LEDs    *
 *                                                                  *
 *  Authors     : Dan Moore                                         *
 *                                                                  *
 ********************************************************************
 *                                                                  *
 *  For bare metal embedded course                                  *
 *                                                                  *
 ********************************************************************/


/** required header files */
#include "stm32f429xx.h"


/** local only definitions */

/* pin definitions*/
#define LED_PIN_ORDINAL     13
#define LED_PIN_SELECTOR    (1 << LED_PIN_ORDINAL)
#define GPIOG_LED_PIN_MODE  (LED_PIN_ORDINAL * 2)

/* phase locked loop configuration definitions */
#define PLL_M   4           // bits 0-5
#define PLL_M_BIT_INDEX     0
#define PLL_N   72          // bits 6-14
#define PLL_N_BIT_INDEX     6
#define PLL_P   0           // bits 16-17
#define PLL_P_BIT_INDEX     16
#define PLL_Q   3           // bits 24-27
#define PLL_Q_BIT_INDEX     24
#define PLL_SRC 1           // bit 22
#define PLL_SRC_BIT_INDEX   22


/** local function prototypes */
void init_micro( void );
void init_external_clock( void );
void init_gpio( void );


/*******************************
 * @brief main
 *
 * Main entry point: initialisation and loop
 *
 * @param None
 * @retval None
 */
int main(void)
{
    init_micro();

    /* Loop forever */
    for(;;) {

        for (int i=0; i < 999999; i++); // sleep

        GPIOG->ODR ^= LED_PIN_SELECTOR;      // toggle LED pin
    }
}

/*******************************
 * @brief init_micro
 *
 * Initialise microcontroller: Enable and configure micro clocks, gpio and peripherals
 *
 * @param None
 * @retval None
 */
void init_micro()
{
    init_external_clock();
    init_gpio();
}

/*******************************
 * @brief init_external_clock
 *
 * Initialise external clock: Enabling and configuration of clock selectors and
 * PLL frequency multipliers.
 *
 * With the external clock we can run at higher speeds than internal clock.
 *
 * @param None
 * @retval None
 */
void init_external_clock()
{
    // enable HSE and wait for HSE to become ready
    RCC->CR |= RCC_CR_HSEON;
    while (!(RCC->CR & RCC_CR_HSERDY));

    // set the power enable clock and voltage regulator
    RCC->APB1ENR |= RCC_APB1ENR_PWREN;
    PWR->CR |= PWR_CR_VOS;

    // configure the FLASH pre-fretch and latency related settings
    // this is required at higher clock speeds where immediate FLASH access is not fast enough
    FLASH->ACR |= FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_PRFTEN | FLASH_ACR_LATENCY_2WS;

    // configure the prescalars HCLK, PLCK1, PCLK2
    // AHB prescaler
    RCC->CFGR |= RCC_CFGR_HPRE_DIV1;
    // APB1 prescaler
    RCC->CFGR |= RCC_CFGR_PPRE1_DIV2;
    // APB2 prescaler
    RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

    // configure the main PLL
    RCC->PLLCFGR =
            (PLL_M << PLL_M_BIT_INDEX) |
            (PLL_N << PLL_N_BIT_INDEX) |
            (PLL_P << PLL_P_BIT_INDEX) |
            (PLL_Q << PLL_Q_BIT_INDEX) |
            (PLL_SRC << PLL_SRC_BIT_INDEX);

    // enable the PLL and wait for it to become ready
    RCC->CR |= RCC_CR_PLLON;
    while (!(RCC->CR & RCC_CR_PLLRDY));

    // select the clock source and wait for it to be set
    RCC->CFGR |= RCC_CFGR_SW_PLL;
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);
}

/*******************************
 * @brief init_gpio
 *
 * Initialise GPIO port for LED output.
 *
 * @param None
 * @retval None
 */
void init_gpio()
{
    // enable AHB1 bus access to GPIO G
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN;

    // set led gpio mode as output (0x10)
    GPIOG->MODER |= (1 << GPIOG_LED_PIN_MODE);        // bit 26 -> 1
    GPIOG->MODER &= ~(1 << (GPIOG_LED_PIN_MODE + 1)); // bit 27 -> 0
}
