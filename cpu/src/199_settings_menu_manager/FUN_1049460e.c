/* @k10d FUN_1049460e @ 0x1049460e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 48 bytes)
 * unit: 199_settings_menu_manager (address-natural: after notify_range_end_to_observers 0x10494596)
 * purpose:
 *   Reached from the candidate only through 4 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1049460e(int param_1,int param_2)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 0x30);
  if (piVar1 != *(int **)(param_1 + 0x34)) {
    do {
      if ((int)((uint32_t *)*piVar1)[1] == param_2) {
        return *(uint32_t *)*piVar1;
      }
      piVar1 = piVar1 + 1;
    } while (piVar1 != *(int **)(param_1 + 0x34));
  }
  return 0;
}
