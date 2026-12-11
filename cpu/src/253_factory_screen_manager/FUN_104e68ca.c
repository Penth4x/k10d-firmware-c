/* @k10d FUN_104e68ca @ 0x104e68ca
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 86 bytes)
 * unit: 253_factory_screen_manager (address-natural: after copy_nine_words_to_object_104e687a 0x104e687a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104e68ca(int param_1,uint32_t param_2,uint32_t param_3,int param_4)

{
  **(uint16_t **)(param_1 + 0xc) = 0;
  **(uint16_t **)(param_1 + 8) = 0x823;
  **(uint16_t **)(param_1 + 0x10) = 0x142;
  **(uint32_t **)(param_1 + 0x14) = param_2;
  **(uint32_t **)(param_1 + 0x18) = param_3;
  **(uint32_t **)(param_1 + 0x1c) = 0;
  **(uint32_t **)(param_1 + 0x20) = 0;
  **(int **)(param_1 + 0x24) = param_4 << 9;
  **(uint32_t **)(param_1 + 0x28) = 0;
  **(ushort **)(param_1 + 0x10) = **(ushort **)(param_1 + 0x10) | 0x8000;
  return 1;
}
