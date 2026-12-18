#ifndef RCC_H
#define RCC_H

#include <stdint.h>

#define RCC_BASE (volatile uint32_t*)(0x40021000)
#define RCC_CR (volatile uint32_t*)((RCC_BASE) + 0x00)
#define RCC_CFGR (volatile uint32_t*)((RCC_BASE) + 0x04)
#define RCC_CRI (volatile uint32_t*)((RCC_BASE) + 0x08)
#define RCC_APB2RSTR (volatile uint32_t*)((RCC_BASE) + 0x0C)
#define RCC_APB1RSTR (volatile uint32_t*)((RCC_BASE) + 0x010)
#define RCC_AHBENR (volatile uint32_t*)((RCC_BASE) + 0x14)
#define RCC_APB2ENR (volatile uint32_t*)((RCC_BASE) + 0x18)
#define RCC_APB1ENR (volatile uint32_t*)((RCC_BASE) + 0x1C)
#define RCC_BDCR (volatile uint32_t*)((RCC_BASE) + 0x20)
#define RCC_CSR (volatile uint32_t*)((RCC_BASE) + 0x24)
#define RCC_AHBRSTR (volatile uint32_t*)((RCC_BASE) + 0x28)
#define RCC_CFGR2 (volatile uint32_t*)((RCC_BASE) + 0x2C)
#define RCC_CFGR3 (volatile uint32_t*)((RCC_BASE) + 0x30)
#define RCC_CR2 (volatile uint32_t*)((RCC_BASE) + 0x34)

#define RCC_TIMEOUT (100000U)

int8_t rcc_deinit();
int8_t rcc_init( /*config*/);


#endif
