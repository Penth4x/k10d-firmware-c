/* @k10d FUN_1044c03e @ 0x1044c03e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_value_to_pointer_1044c036 0x1044c036)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044c03e(uint32_t *param_1,int param_2)

{
  if ((param_2 == 4) || (param_2 == 5)) {
    *param_1 = 2;
  }
  if ((param_2 == 1) || (param_2 == 0)) {
    *param_1 = 1;
  }
  if ((param_2 == 2) || (param_2 == 8)) {
    *param_1 = 0;
  }
  return;
}
