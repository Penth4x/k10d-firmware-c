/* @k10d cpucom_cmd03_param_set_bits_3_4 @ 0x104bb1f0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void cpucom_cmd03_param_set_bits_3_4(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 6) = param_2;
  return;
}
