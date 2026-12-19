/* @k10d cpucom_lens_info_has_field @ 0x1045fcaa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 72 bytes)
 * unit: 134_settings_struct_manager (address-natural: after cpucom_lens_info_get_field 0x1045fc62)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t cpucom_lens_info_has_field(int param_1,int param_2)

{
  uint32_t uVar1;
  
  param_1 = param_1 + 4;
  if (param_2 == 8) {
    uVar1 = 0;
    if ((*(char *)(param_1 + _DAT_105a6204/*ROM*/ + 1) != '\0') ||
       (*(char *)(param_1 + _DAT_105a6204/*ROM*/) != '\0')) {
      uVar1 = 1;
    }
  }
  else {
    uVar1 = 1;
    if ((*(byte *)(*(int *)( DAT_105a61c4/*ROM*/ + param_2 * 8) + param_1) & DAT_105a61c8[param_2 * 8])
        == 0) {
      uVar1 = 0;
    }
  }
  return uVar1;
}
