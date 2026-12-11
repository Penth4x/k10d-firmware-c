/* @k10d FUN_103fec90 @ 0x103fec90
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 089_settings_menu_ui (address-natural: after decode_character_code 0x103fec06)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint FUN_103fec90(void)

{
  byte *caller_r9;
  uint caller_r10;
  char in_ZF;
  
  if (in_ZF != '\x01') {
    caller_r10 = *caller_r9 - 0x20 & 0xffff;
  }
  return caller_r10;
}
