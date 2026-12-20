/* @k10d FUN_104a7e44 @ 0x104a7e44
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 206_settings_registry (address-natural: after handle_message_0xa005_104a7e30 0x104a7e30)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t exif_ifd_tag_factory_get_subifd_factory(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0xa005) {
    uVar1 = *(uint32_t *)(param_1 + 4);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}
