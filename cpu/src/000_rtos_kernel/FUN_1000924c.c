/* @k10d FUN_1000924c @ 0x1000924c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 000_rtos_kernel (address-natural: after copy_0x28c3_bytes_to_low_memory 0x10008134)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1000924c(char *param_1,uint32_t param_2,uint32_t param_3)

{
  char cVar1;
  
  if (*param_1 != '\0') {
    cVar1 = *param_1;
    do {
      (*(code *)0x80000cbc/*SDRAM*/)(cVar1,param_2,param_3);
      param_1 = param_1 + 1;
      cVar1 = *param_1;
    } while (cVar1 != '\0');
  }
  return;
}
