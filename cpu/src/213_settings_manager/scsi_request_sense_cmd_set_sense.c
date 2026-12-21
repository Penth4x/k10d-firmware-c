/* @k10d FUN_104ae1b8 @ 0x104ae1b8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 213_settings_manager (address-natural: after call_helper_with_offset_and_constant 0x104ae1a2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void scsi_request_sense_cmd_set_sense(int param_1,uint8_t param_2,uint8_t param_3,uint8_t param_4)

{
  uint8_t *puVar1;
  
  puVar1 = *(uint8_t **)(param_1 + 0x24);
  *puVar1 = 0x70;
  puVar1[2] = param_2;
  puVar1[7] = 10;
  puVar1[0xc] = param_3;
  puVar1[0xd] = param_4;
  return;
}
