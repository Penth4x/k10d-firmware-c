/* @k10d FUN_104afcb2 @ 0x104afcb2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 84 bytes)
 * unit: 213_settings_manager (address-natural: after release_two_object_members 0x104afc7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t usb_event_task_register_mode(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  
  piVar3 = *(int **)(param_1 + 0x3c);
  uVar1 = 0;
  if (*(char *)(param_1 + 0x38) != '\0') {
    do {
      if (*piVar3 == 0) {
        iVar2 = uVar1 * 4;
        *(uint32_t *)(*(int *)(param_1 + 0x3c) + iVar2) = param_2;
        *(uint32_t *)(*(int *)(param_1 + 0x40) + iVar2) = param_3;
        *(uint32_t *)(*(int *)(param_1 + 0x44) + iVar2) = param_4;
        if (*(int *)(param_1 + 0x20) == 0) {
          *(uint32_t *)(param_1 + 0x20) = param_2;
          *(uint32_t *)(param_1 + 0x48) = param_3;
          *(uint32_t *)(param_1 + 0x4c) = param_4;
        }
        return 1;
      }
      uVar1 = uVar1 + 1 & 0xff;
      piVar3 = piVar3 + 1;
    } while (uVar1 < *(byte *)(param_1 + 0x38));
  }
  return 0;
}
