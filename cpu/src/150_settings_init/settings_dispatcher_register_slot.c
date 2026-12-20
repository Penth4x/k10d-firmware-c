/* @k10d settings_dispatcher_register_slot @ 0x1046c236
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 150_settings_init (address-natural: after settings_dispatcher_on_ack 0x1046c206)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool settings_dispatcher_register_slot(int param_1,int param_2,uint32_t param_3)

{
  bool bVar1;
  
  bVar1 = *(int *)(param_1 + 0x28 + param_2 * 4) == 0;
  if (bVar1) {
    *(uint32_t *)(param_1 + 0x28 + param_2 * 4) = param_3;
  }
  return bVar1;
}
