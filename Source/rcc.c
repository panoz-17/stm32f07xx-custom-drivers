#include <stdint.h>
#include "rcc.h"

static int8_t Wait_Flag_1(volatile uint32_t, uint32_t);
static int8_t Wait_Flag_0(volatile uint32_t, uint32_t);
static int8_t Check_RCC_Config( RCC_Config_t);
static RCC_Config_t Get_Current_RCC_Config (void);

//TO BE MODIFIED TO CHECK EXPECTED FLAG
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

static int8_t Check_RCC_Config( RCC_Config_t conf)
{
    //checks that configuration values are valid
    if(conf.clck_src > 3U)
        return -1;
    
    if(conf.pll_src > 3U)
        return -1;

    if(conf.pll_prediv > 15U)
        return -1;

    if(conf.pll_mul > 15U)
        return -1;

    if(conf.pclck_pre > 7U)
        return -1;

    if(conf.hclck_pre > 15U)
        return -1;

    return 1;
}

static RCC_Config_t Get_Current_RCC_Config (void)
{
    //reads current RCC configuration and returns it
    RCC_Config_t curr;

    curr.clck_src = ( (RCC -> CFGR) & (RCC_CFGR_SWS) ) >> RCC_CFGR_SWS_Pos;
    
    curr.pll_src = ( (RCC -> CFRG) & (RCC_CFGR_PLLSRC) ) >> RCC_CFGR_PLLSRC_Pos;

    curr.pll_prediv = ( (RCC -> CFGR2) & (RCC_CFGR2_PREDIV) ) >> RCC_CFGR2_PREDIV_Pos;

    curr.pll_mul = ( (RCC -> CFGR) & (RCC_CFGR_PLLMUL) ) >> RCC_CFGR_PLLMUL_Pos;

    curr.pclck_pre = ( (RCC -> CFGR) & (RCC_CFGR_PPRE) ) >> RCC_CFGR_PPRE_Pos;

    curr.hclck_pre = ( (RCC -> CFGR) & (RCC_CFGR_HPRE) ) >> RCC_CFGR_HPRE_Pos;  

    return curr;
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

int8_t RCC_Init ( RCC_Config_t conf )
{
    // check conf is valid
    if( Check_RCC_Config( conf ) == -1)
        return -1;

    // get current config
    RCC_Config_t current = Get_Current_RCC_Config();

    // increase flash wait if needed --> TO BE IMPROVED with get_freq
    if ( conf.clck_src != 0 )
        FLASH -> ACR |= (FLASH_ACR_LATENCY); 

    // increase pclck prediv and hclk prediv if needed
    if( current.pclck_pre < conf.pclck_pre)
    {
        RCC -> CFGR &=  ~((~(conf.pclck_pre)) << RCC_CFGR_PPRE_Pos); //set 0
        RCC -> CFGR |= ((conf.pclck_pre) << RCC_CFGR_PPRE_Pos);     // set 1
    }

    if( current.hclck_pre < conf.hclck_pre)
    {
        RCC -> CFGR &=  ~((~(conf.hclck_pre)) << RCC_CFGR_HPRE_Pos); //set 0
        RCC -> CFGR |= ((conf.hclck_pre) << RCC_CFGR_HPRE_Pos);     // set 1
    }

    // enable clock source
    if(conf.clck_src != current.clck_src)
    {
        if( (conf.clck_src == RCC_CFGR_SW_HSI) || ( (conf.clck_src == RCC_CFGR_SW_PLL) && (conf.pll_src == 0 || conf.pll_src == 1)) )
        {
            RCC -> CR |= RCC_CR_HSION;
            if (Wait_Flag_1(  &(RCC -> CR), RCC_CR_HSIRDY) == -1)
            return -1;
        }
        
        if( (conf.clck_src == RCC_CFGR_SW_HSE) || ( (conf.clck_src == RCC_CFGR_SW_PLL) && (conf.pll_src == 2) ) )
        {
            RCC -> CR |= RCC_CR_HSEON;
            if (Wait_Flag_1(  &(RCC -> CR), RCC_CR_HSERDY) == -1)
            return -1;
        }
        
        if( (conf.clck_src == RCC_CFGR_SW_HSI48) || ( (conf.clck_src == RCC_CFGR_SW_PLL) && (conf.pll_src == 3)) )
        {
            RCC -> CR |= RCC_CR2_HSI48ON;
            if (Wait_Flag_1(  &(RCC -> CR2), RCC_CR2_HSI48RDY) == -1)
            return -1;
        }
    }

    // switch temporarily to HSI if PLL has to be reconfigured
    if( conf.clck_src == RCC_CFGR_SW_PLL)
    {
        if( current.pll_src != conf.pll_src || current.pll_prediv != conf.pll_prediv || current.pll_mul != conf.pll_mul)
        {
            RCC -> CR |= RCC_CR_HSION;
            if (Wait_Flag_1(  &(RCC -> CR), RCC_CR_HSIRDY) == -1)
                return -1;

            RCC -> CFGR &= ~(RCC_CFGR_SW); //forces the slection
            if( Wait_Flag_0 ( & (RCC -> CFGR), RCC_CFGR_SWS_Msk ) == -1)
                return -1;
            
            RCC -> CR &= ~(RCC_CR_PLLON);
            if (Wait_Flag_0 ( & (RCC -> CR), RCC_CR_PLLRDY) == -1)
                return -1;

            // set prediv, pll MUL, pll src
            if( current.pll_src != conf.pll_src)
            {
                RCC -> CFGR &=  ~((~(conf.pll_src)) << RCC_CFGR_PLLSRC_Pos); //set 0
                RCC -> CFGR |= ((conf.pll_src) << RCC_CFGR_PLLSRC_Pos);     // set 1
            }

            if( current.pll_prediv != conf.pll_prediv)
            {
                RCC -> CFGR2 &=  ~((~(conf.pll_prediv)) << RCC_CFGR2_PREDIV_Pos); //set 0
                RCC -> CFGR2 |= ((conf.pll_prediv) << RCC_CFGR2_PREDIV_Pos);     // set 1
            }
            
            if( current.pll_mul != conf.pll_mul)
            {
                RCC -> CFGR &=  ~((~(conf.pll_mul)) << RCC_CFGR_PLLMUL_Pos); //set 0
                RCC -> CFGR |= ((conf.pll_mul) << RCC_CFGR_PLLMUL_Pos);     // set 1
            }

            //PLL on
            RCC -> CR |= (RCC_CR_PLLON);
            if( Wait_Flag_1 ( & (RCC -> CR), RCC_CR_PLLRDY) == -1)
                return -1;
        }
    }

    // switch clock and wait for switch flag
    switch (conf.clck_src)
    {
        case 0:
            RCC -> CFGR &= ~(3U << 0);
            if ( Wait_flag_0 ( &(RCC -> CFGR), RCC_CFGR_SWS) 
                    return -1;
        break;

        case 1: //IMPLEMENT CHECK
            RCC -> CFGR &= ~(1U << 1);
            RCC -> CFGR |= (1U << 0);
        break;
        
        case 2:
            RCC -> CFGR &= ~(1U << 0);
            RCC -> CFGR |= (1U << 1);
        break;
        
        case 0:
            RCC -> CFGR |= (3U << 0);
            if ( Wait_flag_1 ( &(RCC -> CFGR), RCC_CFGR_SWS) 
                return -1;
        break;
    }

    // if needed, decrease flash wait
    if ( conf.clck_src == 0 )
        FLASH -> ACR &= ~(FLASH_ACR_LATENCY); 

    //if needed, decrease pclck and hclck prescaler
    if( current.pclck_pre > conf.pclck_pre)
    {
        RCC -> CFGR &=  ~((~(conf.pclck_pre)) << RCC_CFGR_PPRE_Pos); //set 0
        RCC -> CFGR |= ((conf.pclck_pre) << RCC_CFGR_PPRE_Pos);     // set 1
    }

    if( current.hclck_pre > conf.hclck_pre)
    {
        RCC -> CFGR &=  ~((~(conf.hclck_pre)) << RCC_CFGR_HPRE_Pos); //set 0
        RCC -> CFGR |= ((conf.hclck_pre) << RCC_CFGR_HPRE_Pos);     // set 1
    }

    // turn off old clock source
    if(!(conf.clck_src == 0 || (conf.clck_src == 2 && conf.pll_src < 2) ) )
    {
        RCC -> CR &= ~(RCC_CR_HSION);
        if ( Wait_flag_0 ( &(RCC -> CR), RCC_CR_HSIRDY) 
                return -1;
    }

    if(!(conf.clck_src == 1 || (conf.clck_src == 2 && conf.pll_src == 2) )
    {
        RCC -> CR &= ~(RCC_CR_HSEON);
        if ( Wait_flag_0 ( &(RCC -> CR), RCC_CR_HSERDY) 
                return -1;
    }

    if(!(conf.clck_src == 3 || (conf.clck_src == 2 && conf.pll_src == 3) )
    {
        RCC -> CR2 &= ~(RCC_CR2_HSI48ON);
        if ( Wait_flag_0 ( &(RCC -> CR2), RCC_CR2_HSI48RDY) 
                return -1;
    }

}

int8_t rcc_peripheral_enable()

int8_t rcc_peripheral_disable()

int8_t rcc_peripheral_reset()

rcc_get_frequency //for sysclck, hclck, pclck
//NEXT THING TO DO, TO USE IN INIT

