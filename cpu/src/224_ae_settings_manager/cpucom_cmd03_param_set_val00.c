/* @k10d cpucom_cmd03_param_set_val00 @ 0x104bb1da
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void cpucom_cmd03_param_set_val00(uint16_t *param_1,uint16_t param_2)

{
  *param_1 = param_2;
  return;
}
