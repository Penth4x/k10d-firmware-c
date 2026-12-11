/* @k10d FUN_104289aa @ 0x104289aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 100 bytes)
 * unit: 107_settings_manager (address-natural: after copy_bytes_to_offset_0x98 0x10428964)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104289aa(int param_1,int param_2,uint8_t param_3,int param_4)

{
  if (param_4 == 0) {
    if (*(char *)(param_1 + 0x148) != '\0') {
      *(uint8_t *)(param_1 + 0x98 + param_2) = param_3;
    }
  }
  else if (param_4 == 1) {
    if (((0xaf < param_2) && (param_2 < 0xd8)) && (*(char *)(param_1 + 0x170) != '\0')) {
      *(uint8_t *)(param_1 + param_2 + 0xc0) = param_3;
    }
  }
  else if ((((param_4 == 2) && (0xaf < param_2)) && (param_2 < 0xd8)) &&
          (*(char *)(param_1 + 0x198) != '\0')) {
    *(uint8_t *)(param_1 + param_2 + 0xe8) = param_3;
  }
  return;
}
