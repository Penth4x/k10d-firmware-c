/* @k10d FUN_104e620a @ 0x104e620a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 253_factory_screen_manager (address-natural: after init_object_with_vtable_and_flag 0x104e61c2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104e620a(int param_1, int param_2, int param_3, int param_4)

{
  (void)param_1;
  (void)param_2;
  (void)param_3;
  *(uint16_t *)(param_4 + 700) = 0x3001;
  *(uint16_t *)(param_4 + 0x2be) = 0;
  *(uint16_t *)(param_4 + 0x2e4) = 1;
  return 1;
}
