/* @k10d FUN_10011994 @ 0x10011994
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 000_rtos_kernel (address-natural: after check_task_state_and_activate 0x1001194c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10011994(void)

{
  int r0_in;
  uint32_t uVar1;
  
  if (r0_in == 0x10) {
    cre_tsk_insert_setup(__frv_reg_unset(4), __frv_reg_unset(5));
    uVar1 = 0;
  }
  else {
    uVar1 = 0xffffffd7;
  }
  return uVar1;
}
