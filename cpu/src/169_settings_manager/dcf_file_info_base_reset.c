/* @k10d dcf_file_info_base_reset @ 0x1047dfc8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 50 bytes)
 * unit: 169_settings_manager (address-natural: after dcf_file_info_base_delete 0x1047dfa4)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void dcf_file_info_base_reset(uint32_t *param_1)

{
  *param_1 = 0;
  param_1[1] = 0xffffffff;
  param_1[3] = 0xffffffff;
  param_1[4] = 0;
  param_1[5] = 0;
  *(uint8_t *)(param_1 + 6) = 0;
  *(uint8_t *)((int)param_1 + 0x19) = 0;
  *(uint16_t *)(param_1 + 2) = 0;
  *(uint16_t *)((int)param_1 + 10) = 0;
  return;
}
