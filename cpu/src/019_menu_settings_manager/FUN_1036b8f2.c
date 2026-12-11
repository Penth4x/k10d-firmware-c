/* @k10d FUN_1036b8f2 @ 0x1036b8f2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 019_menu_settings_manager (address-natural: after store_result_to_global 0x1036b8cc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1036b8f2(void)

{
  (*(volatile uint32_t *)0x800043a4) = 0;
  return;
}
