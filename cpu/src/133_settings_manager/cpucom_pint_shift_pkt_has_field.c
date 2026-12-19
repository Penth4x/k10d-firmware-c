/* @k10d cpucom_pint_shift_pkt_has_field @ 0x1045f602
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_pint_shift_pkt_get_field 0x1045f5e8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t cpucom_pint_shift_pkt_has_field(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((*(char *)(param_1 + 5) != '\0') || (*(char *)(param_1 + 4) != '\0')) {
    uVar1 = 1;
  }
  return uVar1;
}
