/* @k10d FUN_104e67d2 @ 0x104e67d2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_nine_words_to_object_104e6668 0x104e6668)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_104e67d2(int param_1)

{
  return (**(ushort **)(param_1 + 0xc) & 0x8000) != 0;
}
