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
uint32_t FUN_104e620a(void)

{
  int r7_in;
  
  *(uint16_t *)(r7_in + 700) = 0x3001;
  *(uint16_t *)(r7_in + 0x2be) = 0;
  *(uint16_t *)(r7_in + 0x2e4) = 1;
  return 1;
}
