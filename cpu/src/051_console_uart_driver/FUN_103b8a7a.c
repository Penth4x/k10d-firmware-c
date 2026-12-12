/* @k10d FUN_103b8a7a @ 0x103b8a7a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 051_console_uart_driver (address-natural: after copy_word_from_helper 0x103b8a54)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103b8a7a(int param_1,int param_2,uint32_t param_3)

{
  if (param_2 == 0x50001) {
    *(uint32_t *)(param_1 + 0x60) = param_3;
  }
  return 1;
}
