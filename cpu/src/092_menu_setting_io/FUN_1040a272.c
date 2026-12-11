/* @k10d FUN_1040a272 @ 0x1040a272
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 092_menu_setting_io (address-natural: after get_or_create_sram_object_1040a240 0x1040a240)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1040a272(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5)

{
  *(uint32_t *)(param_1 + 0x30) = param_2;
  *(uint32_t *)(param_1 + 0x34) = param_3;
  *(uint32_t *)(param_1 + 0x38) = param_4;
  *(uint32_t *)(param_1 + 0x3c) = param_5;
  return;
}
