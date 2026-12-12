/* @k10d FUN_104e6766 @ 0x104e6766
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_nine_words_to_object_104e6668 0x104e6668)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104e6766(int param_1)

{
  uint32_t uVar1;
  ushort *puVar2;
  
  uVar1 = 0;
  puVar2 = *(ushort **)(param_1 + 0xc);
  if (((*puVar2 & 0x800) == 0) && ((*puVar2 & 0x1000) == 0)) {
    if ((*puVar2 & 0x100) != 0) {
      uVar1 = 1;
    }
  }
  else {
    **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) | 0x800;
  }
  return uVar1;
}
