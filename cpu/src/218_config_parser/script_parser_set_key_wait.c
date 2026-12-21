/* @k10d FUN_104b5fe6 @ 0x104b5fe6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 218_config_parser (address-natural: after parse_and_store_error_code 0x104b5ee4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void script_parser_set_key_wait(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x1c) = param_2;
  *(uint8_t *)(param_1 + 0x18) = 0;
  return;
}
