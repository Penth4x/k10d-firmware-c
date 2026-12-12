/* @k10d FUN_10535be4 @ 0x10535be4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 293_system_parameter_manager (address-natural: after cls_10621600_delete 0x10535bac)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10535be4(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x10) = param_2;
  *(uint32_t *)(param_1 + 0x20) = 1;
  *(uint16_t *)(param_1 + 0xc) = 0x4003;
  return;
}
