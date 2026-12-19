/* @k10d cpucom_pkt_n_has_field @ 0x1046080c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 204 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_n_get_field 0x10460770)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t cpucom_pkt_n_has_field(int param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  switch(param_2) {
  case 0:
    uVar1 = 0;
    if ((*(char *)(param_1 + 5) != '\0') || (*(char *)(param_1 + 4) != '\0')) {
      uVar1 = 1;
    }
    break;
  case 1:
    uVar1 = 0;
    if ((*(char *)(param_1 + 7) != '\0') || (*(char *)(param_1 + 6) != '\0')) {
      uVar1 = 1;
    }
    break;
  case 2:
    uVar1 = 0;
    if ((((*(char *)(param_1 + 7) != '\0') || (*(char *)(param_1 + 6) != '\0')) ||
        (*(char *)(param_1 + 5) != '\0')) || (*(char *)(param_1 + 4) != '\0')) {
      uVar1 = 1;
    }
    break;
  case 3:
    uVar1 = 0;
    if ((*(char *)(param_1 + 9) != '\0') || (*(char *)(param_1 + 8) != '\0')) {
      uVar1 = 1;
    }
    break;
  case 4:
    uVar1 = 1;
    if ((*(byte *)(param_1 + 10) & 0xe0) == 0) {
      uVar1 = 0;
    }
    break;
  case 5:
    uVar1 = 1;
    if ((*(byte *)(param_1 + 10) & 0x1f) == 0) {
      uVar1 = 0;
    }
    break;
  case 6:
    uVar1 = 1;
    if (*(char *)(param_1 + 10) == '\0') {
      uVar1 = 0;
    }
    break;
  case 7:
    uVar1 = 1;
    if (*(char *)(param_1 + 0xb) == '\0') {
      uVar1 = 0;
    }
  default:
    break;
  }
  return uVar1;
}
