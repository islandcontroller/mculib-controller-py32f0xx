/*!****************************************************************************
 * @file
 * linker_script_py32f002ax5.ld
 *
 * @brief
 * Device specific linker script for PY32F002Ax5 application code
 *
 * @date  22.11.2026
 ******************************************************************************/

/* Stack and heap memory size definitions                                     */
__min_heap_size = 0;                /* Minimum required heap size             */
__stack_size = 1024;                /* Reserved stack size                    */ 

/* Memories definition                                                        */
MEMORY
{
  FLASH     (rx)  : ORIGIN = 0x08000000, LENGTH = 20K
  RAM       (xrw) : ORIGIN = 0x20000000, LENGTH = 3K
}

/* Include common definitions                                                 */
INCLUDE linker_script_common.ld