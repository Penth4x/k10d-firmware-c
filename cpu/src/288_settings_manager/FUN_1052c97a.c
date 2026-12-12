/* @k10d FUN_1052c97a @ 0x1052c97a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 288_settings_manager (address-natural: after init_buffer_and_dispatch_event_1052c8fa 0x1052c8fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1052c97a(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 8) = 0;
  return param_2;
}
