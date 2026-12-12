/* @k10d FUN_104e679c @ 0x104e679c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_nine_words_to_object_104e6668 0x104e6668)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104e679c(int param_1)

{
  **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) & 0x7fff;
  **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) | 0x800;
  **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) & 0xf7ff;
  **(uint16_t **)(param_1 + 0xc) = 0;
  return 1;
}
