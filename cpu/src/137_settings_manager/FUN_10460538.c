/* @k10d FUN_10460538 @ 0x10460538
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 82 bytes)
 * unit: 137_settings_manager (address-natural: after extract_field_from_struct_104604e8 0x104604e8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10460538(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if ((param_2 == 0xc) || (param_2 == 0xd)) {
    uVar1 = 0;
    if ((*(char *)(param_1 + 4 + *(int *)(&DAT_105a6718/*ROM*/ + param_2 * 8) + 1) != '\0') ||
       (*(char *)(param_1 + 4 + *(int *)(&DAT_105a6718/*ROM*/ + param_2 * 8)) != '\0')) {
      uVar1 = 1;
    }
  }
  else {
    uVar1 = 1;
    if ((*(byte *)(*(int *)(&DAT_105a6718/*ROM*/ + param_2 * 8) + param_1 + 4) &
        (&DAT_105a671c/*ROM*/)[param_2 * 8]) == 0) {
      uVar1 = 0;
    }
  }
  return uVar1;
}
