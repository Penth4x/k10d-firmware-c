/* @k10d FUN_104e66b8 @ 0x104e66b8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 88 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_nine_words_to_object_104e6668 0x104e6668)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104e66b8(int param_1,uint32_t param_2,uint32_t param_3)

{
  **(uint16_t **)(param_1 + 0xc) = 0;
  **(uint16_t **)(param_1 + 8) = 0x400;
  **(uint16_t **)(param_1 + 0x10) = 0x142;
  **(uint32_t **)(param_1 + 0x14) = param_2;
  **(uint32_t **)(param_1 + 0x18) = param_3;
  **(uint32_t **)(param_1 + 0x1c) = 0;
  **(uint32_t **)(param_1 + 0x20) = 0;
  **(uint32_t **)(param_1 + 0x24) = 0x200;
  **(uint32_t **)(param_1 + 0x28) = 0;
  **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) | 0x8000;
  return 1;
}
