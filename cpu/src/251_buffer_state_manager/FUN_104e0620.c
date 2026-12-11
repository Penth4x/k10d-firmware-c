/* @k10d FUN_104e0620 @ 0x104e0620
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 251_buffer_state_manager (address-natural: after cls_105bca70_delete 0x104e05b4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104e0620(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x1018) = param_2;
  return 1;
}
