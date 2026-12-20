/* @k10d fat_drive_desc_is_present @ 0x1047e63e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 170_settings_manager (address-natural: after fat_drive_desc_is_ready 0x1047e61c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t fat_drive_desc_is_present(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (((*(char *)(param_1 + 1) != '\0') && (*(char *)(param_1 + 4) == '\0')) &&
     (*(char *)(param_1 + 5) == '\0')) {
    uVar1 = 1;
  }
  return uVar1;
}
