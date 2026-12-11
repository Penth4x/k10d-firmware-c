/* @k10d FUN_104e3996 @ 0x104e3996
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after init_object_with_vtable_and_flags 0x104e3954)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104e3996(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5)

{
  *(uint32_t *)(param_1 + 8) = param_2;
  *(uint32_t *)(param_1 + 0x28) = param_3;
  *(uint32_t *)(param_1 + 0x20) = param_4;
  *(uint32_t *)(param_1 + 0x24) = param_5;
  return;
}
