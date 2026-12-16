/* @k10d FUN_104536e2 @ 0x104536e2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 114 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_ram_flag_40030001 0x10453466)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
volatile void * FUN_104536e2(uint32_t param_1,uint32_t param_2)

{
  volatile void *puVar1;
  
  puVar1 = (volatile void *)0x0;
  switch(param_2) {
  case 0:
    puVar1 = (volatile void *)&DAT_40030100;
    break;
  case 1:
    puVar1 = (volatile void *)&DAT_40030140;
    break;
  case 2:
    puVar1 = (volatile void *)&DAT_40030180;
    break;
  case 3:
    puVar1 = (volatile void *)&DAT_400301c0;
    break;
  case 4:
    puVar1 = (volatile void *)&DAT_40030200;
    break;
  case 5:
    puVar1 = (volatile void *)&DAT_40030210;
    break;
  case 6:
    puVar1 = (volatile void *)&DAT_40030220;
    break;
  case 7:
    puVar1 = (volatile void *)&DAT_40030230;
    break;
  case 8:
    puVar1 = (volatile void *)&DAT_40030300;
    break;
  case 9:
    puVar1 = (volatile void *)&DAT_40030310;
    break;
  case 10:
    puVar1 = (volatile void *)&DAT_40030320;
    break;
  case 0xb:
    puVar1 = (volatile void *)&DAT_40030330;
  default:
    break;
  }
  return puVar1;
}
