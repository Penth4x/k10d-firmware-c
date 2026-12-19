/* @k10d cpucom_lens_info_copy_in @ 0x1045fd20
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 134_settings_struct_manager (address-natural: after cpucom_lens_info_mask_byte 0x1045fd04)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void cpucom_lens_info_copy_in(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0x45;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_1 + 4) = *(uint8_t *)(iVar1 + param_2);
  } while (iVar1 != 0);
  return;
}
