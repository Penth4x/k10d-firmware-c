/* @k10d FUN_10459608 @ 0x10459608
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after manage_kernel_object_handle 0x10459554)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "syscall_traps.h"
bool FUN_10459608(int *param_1)

{
  int iVar1;
  
  iVar1 = -3;
  if (0 < *param_1) {
    iVar1 = __trap_cancel_timeout_queue_entry((int)(short)*param_1);   /* stock: int #0x40, r12 = 0x10010f50 */
  }
  return iVar1 == 0;
}
