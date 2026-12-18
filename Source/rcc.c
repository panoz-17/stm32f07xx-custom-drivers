#include <stdint.h>
#include "rcc.h"


static int8_t Wait_Flag_1(volatile uint32_t *reg, uint32_t flag )
{  
    //check that flag is 1
    for(int i = 0; i < RCC_TIMEOUT; i++)
    {
        if (( (*reg) & flag ) == flag)
            return 1;
    }
    return -1;
}

static int8_t Wait_Flag_0( volatile uint32_t *reg, uint32_t not_flag)
{
    //check that flag is 0
    for( int i = 0; i < RCC_TIMEOUT; i++)
    {
        if( ((*reg) & not_flag) == 0U)
            return 1;
    }
    return -1;
}

int8_t RCC_DeInit( void )
{
    //goes to reset values: HSI 8MHz, PLL off, HSE off, default prescalers, interrupt disabled, interrupt flags cleared

    // HSI oscillator on
    RCC -> CR |= RCC_CR_HSION;

    // wait for HSI flag
    if (Wait_Flag_1(  &(RCC -> CR), RCC_CR_HSIRDY) == -1)
        return -1;

    // selct HSI (value 00)
    RCC -> CFGR &= ~(RCC_CFGR_SW); //forces the slection

    // wait for selection
    if( Wait_Flag_0 ( & (RCC -> CFGR), RCC_CFGR_SWS_Msk ) == -1)
        return -1;

    //turn off PLL
    RCC -> CR &= ~(RCC_CR_PLLON);
    if (Wait_Flag_0 ( & (RCC -> CR), RCC_CR_PLLRDY) == -1)
        return -1;

    // turn off other clocks and waits for flags
    RCC -> CR &= ~(RCC_CR_HSEON);
    if( Wait_Flag_0 ( & (RCC -> CR), RCC_CR_HSERDY ) ==-1)
        return -1;
    
    RCC -> CR &= ~(RCC_CR_HSEBYP); 
    RCC -> CR &= ~(RCC_CR_CSSON);

    RCC -> CR2 &= ~(RCC_CR2_HSI48ON);
    if( Wait_Flag_0 ( & (RCC -> CR2), RCC_CR2_HSI48RDY ) ==-1)
        return -1;

    //reset configuration
    RCC -> CFGR &= 0U;
    RCC -> CFGR2 &= 0U;
    RCC -> CFGR3 &= 0U;

    //turn off flash wait
    FLASH -> ACR &= ~(FLASH_ACR_LATENCY); 

    //make sure that prefetch buffer is enabled
    FLASH -> ACR |= (FLASH_ACR_PRFTBE);
    if (Wait_Flag_1( & (FLASH -> ACR), FLASH_ACR_PRFTBS) == -1)
        return -1;

    //disable interrupts and clear interrupt flags
    RCC -> CIR &= ~(127U << 8); //interrupts disable
    RCC -> CIR |= (255U << 16); //clear interrupt flags
    
    return 1;
}

int8_t rcc_init (RCC_TypeDef *rcc, RCC_Config_t *conf)
{
    //0) check conf is valid
    //1) get current config
    //2) increase flash wait if needed
    //3) enable clock source
    //4) wait for enabling
    //5) switch to HSI if PLL has to be reconfigured
    //6) set prescaler, PLL
    //7) wait for setting flags
    //8) switch clock and wait for switch flag
    //9) if needed, decrease flash wait
    //10) turn off old clock source
    //
    //
    //DIFFERENT CLOCK SOURCES NEED DIFFERENT SETUPS
    //CONSIDER WRITING SEPARATE FUNCTIONS RATHER THAN SWITCH BODY
}

int8_t rcc_peripheral_enable()

int8_t rcc_peripheral_disable()

int8_t rcc_peripheral_reset()

rcc_get_frequency //for sysclck, hclck, pclck


