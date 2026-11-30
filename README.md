# mculib-controller-py32f0xx

MCU system library for Puya Semiconductor PY32F0xx series MCU

## Setup Notes

* Clone into `<project root>\Controller\PY32F0xx\` with `--recursive` tag
* Template files
  * Exclude `Template` folder from builds
  * Copy template files into parent `Controller` folder and modify to suit system needs
* Target Processor settings
  * Architecture: Armv6-M (`-march=armv6-m`)
  * CPU: Cortex-M0+ (`-mcpu=cortex-m0plus`)
  * Thumb mode (`-mthumb`)
* Linker settings
  * Add this `PY32F0xx` folder to the linker search path (it needs to be able to find `linker_script_common.ld`).
  * Linker scripts for each type are provided:
    * `linker_script_py32f002ax5.ld` (20 kB FLASH, 3 kB SRAM)
    * `linker_script_py32f003x4.ld` (16 kB FLASH, 2 kB SRAM)
    * `linker_script_py32f003x6.ld` (32 kB FLASH, 4 kB SRAM)
    * `linker_script_py32f003x7.ld` (48 kB FLASH, 6 kB SRAM)
    * `linker_script_py32f003x8.ld` (64 kB FLASH, 8 kB SRAM)

### Processor Selection
```C
#define PY32F002Ax5 /*!< PY32F002Ax5 Series (linker_script_py32f002ax5.ld)
  PY32F002AL15S PY32F002AW15S PY32F002AA15M PY32F002AA15N PY32F002AF15P
  PY32F002AW15U
*/

#define PY32F003x4  /*!< PY32F003x4 Series (linker_script_py32f003x4.ld)
  PY32F003F14P6 PY32F003F14U6 PY32F003L24D6 PY32F003F14U7 PY32F003F14P7
*/

#define PY32F003x6  /*!< PY32F003x6 Series (linker_script_py32f003x6.ld)
  PY32F003F16P6 PY32F003F26P6 PY32F003F36P6 PY32F003F56P6 PY32F003F16U6
  PY32F003F26U6 PY32F003W16S6 PY32F003L16S6 PY32F003L26D6 PY32F003F16U7 
  PY32F003F16P7 PY32F003F26P7 PY32F003L16S7
*/

#define PY32F003x7  /*!< PY32F003x7 Series (linker_script_py32f003x7.ld)
  PY32F003F17U6
*/

#define PY32F003x8  /*!< PY32F003x8 Series (linker_script_py32f003x8.ld)
  PY32F003F18P6 PY32F003F48P6 PY32F003F68P6 PY32F003F18U6 PY32F003F18S6
  PY32F003W18S6 PY32F003A18N6 PY32F003L18S6 PY32F003L28S6 PY32F003L28D6
  PY32F003F18U7 PY32F003F18P7 PY32F003F68P7 PY32F003W18S7
*/
```

## JLink flashloader

In order to use JLink debug probes with this MCU, you need to add the `JLinkDevices.xml` and flashloader to your `~/.config/SEGGER/` path. The `Tools` folder contains a convenience script `install_jlink` to do this for you:

    Tools/install_jlink.sh

## Debug support (SVD)

The SVD file for this MCU is included in the `Tools` folder:

    Tools/PY32F002Axx.svd
    Tools/PY32F003xx.svd