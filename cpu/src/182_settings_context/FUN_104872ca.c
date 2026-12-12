/* @k10d FUN_104872ca @ 0x104872ca
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 182_settings_context (address-natural: after modset_parser_singleton 0x10487298)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_104872ca(int param_1,int param_2)

{
  if (param_2 == 2) {
    if (*(char *)(param_1 + 0x6c) != '\0') {
      param_1 = *(int *)(param_1 + 0x84);
    }
  }
  else if (param_2 == 1) {
    *(uint8_t *)(param_1 + 0x31) = 1;
  }
  return param_1;
}
