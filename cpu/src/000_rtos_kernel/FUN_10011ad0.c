/* @k10d FUN_10011ad0 @ 0x10011ad0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 000_rtos_kernel (address-natural: after empty_kernel_stub_10011a1e 0x10011a1e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10011ad0(int param_1)

{
  remove_node_from_timeout_queue_10011a20((short *)(param_1 + -0xe));
  return;
}
