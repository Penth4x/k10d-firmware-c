/* @k10d FUN_104ea464 @ 0x104ea464
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 255_debug_menu_settings (address-natural: after cls_105c20d0_delete 0x104ea42a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104ea464(int param_1)

{
  if (*(int *)(param_1 + 8) != 0) {
    *(uint32_t *)(param_1 + 8) = 0;
  }
  return;
}
