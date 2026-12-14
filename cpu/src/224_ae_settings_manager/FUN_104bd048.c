/* @k10d FUN_104bd048 @ 0x104bd048
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 172 bytes)
 * unit: 224_ae_settings_manager (address-natural: after dispatch_event_by_type_104bcec8 0x104bcec8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104bd048(int param_1,uint32_t param_2,int *param_3)

{
  int r1_in;
  int iVar1;
  char in_ZF;
  
  if (in_ZF == '\x01') {
    return 0;
  }
  iVar1 = *param_3;
  if (iVar1 == 3) {
    if (r1_in == 0) {
      return 0;
    }
    if (*(char *)(param_1 + 0x1d) != '\0') {
      *(uint8_t *)(param_3 + 4) = 1;
    }
    iVar1 = **(int **)(param_1 + 4);
    (((vtbl_entry*)(iVar1))[2].fn)((int)*(int **)(param_1 + 4) + (int)((vtbl_entry*)(iVar1))[2].adj);
    return 0;
  }
  if (iVar1 == 0) {
    *(uint32_t *)(param_1 + 0x2c) = 0;
    if (r1_in == 0) {
      *(uint32_t *)(param_1 + 0x28) = 1;
      goto LAB_104bd0e6;
    }
  }
  else if (iVar1 == 1) {
    *(int *)(param_1 + 0x2c) = param_3[1];
    if (r1_in == 0) {
      *(uint32_t *)(param_1 + 0x28) = 0;
      goto LAB_104bd0e6;
    }
  }
  else {
    if (iVar1 != 2) {
      return 0;
    }
    *(uint32_t *)(param_1 + 0x2c) = 0;
    if (r1_in == 0) {
      *(uint32_t *)(param_1 + 0x28) = 1;
LAB_104bd0e6:
      set_flg_obj((uint32_t *)(param_1 + 0x20), __frv_reg_unset(5));
      return 0;
    }
  }
  invoke_listener_slot_two((int *)(param_1 + 4),param_2,(uint32_t)param_3);
  return 0;
}
