/* @k10d FUN_10494b72 @ 0x10494b72
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 199_settings_menu_manager (address-natural: after cls_105b4bbc_delete 0x10494b3a)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10494b72(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  if (*param_2 < 2) {
    *param_2 = 2;
  }
  if (*param_3 < 2) {
    *param_3 = 2;
  }
  return;
}
