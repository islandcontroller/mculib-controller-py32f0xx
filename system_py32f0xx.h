/*!****************************************************************************
 * @file
 * system_py32f0xx.h
 *
 * @brief
 * Early system initialisation
 *
 * @date  21.11.2026
 ******************************************************************************/

#ifndef SYSTEM_PY32F0xx_H_
#define SYSTEM_PY32F0xx_H_

/*- Header files -------------------------------------------------------------*/
#include <stdint.h>


/*- Global Variables ---------------------------------------------------------*/
/*! AHB Prescaler shift Look-Up Table                                         */
extern const uint8_t AHBPrescTable[16];

/*! APB Prescaler shift Look-Up Table                                         */
extern const uint8_t APBPrescTable[8];

/*! Factory-trimmed HSI frequency Look-Up Table                               */
extern const uint32_t HSIFreqTable[8];

/*! Calculated SYSCLK frequency in Hz                                         */
extern volatile uint32_t SystemCoreClock;


/*- Exported methods ---------------------------------------------------------*/
void SystemInit(void);
void SystemCoreClockUpdate(void);

#endif /* SYSTEM_PY32F0xx_H_ */