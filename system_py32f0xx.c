/*!****************************************************************************
 * @file
 * system_py32f0xx.c
 *
 * @brief
 * Early system initialisation
 *
 * @date  21.11.2026
 ******************************************************************************/

/*- Header filSes ------------------------------------------------------------*/
#include "py32f0xx.h"
#include "system_py32f0xx.h"


/*- Compiler options ---------------------------------------------------------*/
#pragma GCC push_options
#pragma GCC optimize("O1")


/*- Prototypes ---------------------------------------------------------------*/
static uint32_t ulCalcHsiFreq(void);


/*- Global variables ---------------------------------------------------------*/
/*! AHB Prescaler shift Look-Up Table                                         */
const uint8_t AHBPrescTable[16] = { [0 ... 7] = 0, 1, 2, 3, 4, 6, 7, 8, 9};

/*! APB Prescaler shift Look-Up Table                                         */
const uint8_t APBPrescTable[8] = { [0 ... 3] = 0, 1, 2, 3, 4};

/*! Factory-trimmed HSI frequency Look-Up Table                               */
const uint32_t HSIFreqTable[8] = { 4e6, 8e6, 16e6, 22.12e6, 24e6, [5 ... 7] = 4e6};

/*! Calculated SYSCLK frequency in Hz                                         */
volatile uint32_t SystemCoreClock;


/*- Public interface ---------------------------------------------------------*/
/*!*****************************************************************************
 * @brief
 * Early system init
 * 
 * Configures relocateable interrupt vector table, enables FPU coprocessor ac-
 * cess and initialises calculated SYSCLK frequency variable.
 * 
 * @date  19.08.2023
 ******************************************************************************/
void SystemInit(void)
{
  // Set vector table address (placed by linker)
  extern const void _vector_base;
  SCB->VTOR = (uint32_t)&_vector_base & SCB_VTOR_TBLOFF_Msk;

  // Update system core clock
  SystemCoreClockUpdate();
}

/*!*****************************************************************************
 * @brief
 * Calculate HCLK from current configuration
 * 
 * @date  19.08.2023
 ******************************************************************************/
void SystemCoreClockUpdate(void)
{
  uint32_t ulCfgR = RCC->CFGR;

  // Select base clock source
  uint32_t ulBaseClk;
  switch (ulCfgR & RCC_CFGR_SWS)
  {
    case RCC_CFGR_SWS_HSI: ulBaseClk = ulCalcHsiFreq(); break;
    case RCC_CFGR_SWS_HSE: ulBaseClk = HSE_VALUE;       break;
    case RCC_CFGR_SWS_LSI: ulBaseClk = LSI_VALUE;       break;
    default:
      // Invalid hardware config
      __builtin_unreachable();
  }

  // Apply AHB prescaler
  uint32_t ulPrescInd = (ulCfgR & RCC_CFGR_HPRE) >> RCC_CFGR_HPRE_Pos;
  SystemCoreClock = ulBaseClk >> AHBPrescTable[ulPrescInd];
}


/*- Private functions --------------------------------------------------------*/
/*!****************************************************************************
 * @brief 
 * Determine HSI frequency from configuration
 * 
 * HSI frequency is configurable in RCC->ICSCR bits "HSI_FS", and can further
 * be pre-scaled by RCC->CR "HSIDIV" field.
 * 
 * @return  (uint32_t)  Pre-scaled frequency of HSI in Hz.
 * @date  21.11.2026
 ******************************************************************************/
static uint32_t ulCalcHsiFreq(void)
{
  uint32_t ulShiftDiv = (RCC->CR & RCC_CR_HSIDIV) >> RCC_CR_HSIDIV_Pos;
  uint32_t ulHsiBase = HSIFreqTable[(RCC->ICSCR & RCC_ICSCR_HSI_FS) >> RCC_ICSCR_HSI_FS_Pos];
  return ulHsiBase >> ulShiftDiv;
}


/*- Restore compiler options -------------------------------------------------*/
#pragma GCC pop_options
