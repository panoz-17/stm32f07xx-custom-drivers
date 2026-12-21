#ifndef RCC_H
#define RCC_H

#include <stdint.h>

#define RCC_TIMEOUT (100000U)

typedef struct
{
    //clock source: expected RCC_CFGR_SW_HSI/PLL/HSE/HSE48
    uint32_t clck_src; 
    
    //PLL input
    uint32_t pll_src;
    
    //prediv for pll
    uint32_t pll_prediv;

    //PLL mul factor
    uint32_t pll_mul;

    //prescaler p
    uint32_t pclck_pre;

    //prescaler h
    uint32_t hclck_pre;

}RCC_Config_t;

int8_t RCC_DeInit(void);
int8_t RCC_Init( /*config*/);


#endif
