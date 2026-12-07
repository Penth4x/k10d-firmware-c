/* @k10d dispatch_mode_state_transition_103acf06 @ 0x103acf06
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 048_menu_item_builder (unit names are model-proposed)
 * purpose:
 *   Updates an object's state via virtual calls based on a mode index and status flags.
 * summary:
 *   The function retrieves an object pointer from param_1+8 and invokes a virtual method
 *   (slot 2) with arguments 0 and 1 to initialize or update state. It then switches on a
 *   byte at param_1+0x48, calling helper functions (get_setting_199, get_setting_0xc4,
 *   etc.) with a pointer from param_1+0x28 to determine a final state. Depending on the
 *   mode and the return value of these helpers, it may call the virtual method again with
 *   argument 1 or skip it, effectively gating a state transition based on the current mode
 *   and status.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Instruction at (ram,0x103acf92) overlaps instruction at (ram,0x103acf90)
    */

void dispatch_mode_state_transition_103acf06(void *param_1)

{
  char cVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  iVar5 = (int)param_1 + 8;
  iVar2 = menu_item_register(iVar5,0x209000c);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),0);
  iVar2 = menu_item_register(iVar5,0x2090079);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
  iVar2 = menu_item_register(iVar5,0x2090080);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
  uVar3 = 0;
  uVar4 = 0;
  switch(*(uint8_t *)((int)param_1 + 0x48)) {
  case 6:
    iVar2 = get_setting_199(*(int *)((int)param_1 + 0x28));
    if (iVar2 != 0) {
      if (iVar2 == 1) {
        if (*(char *)((int)param_1 + 0x4d) != '\0') {
          uVar4 = 0x209007d;
          goto LAB_103ad1f2;
        }
      }
      else if (iVar2 == 2) {
        if (*(char *)((int)param_1 + 0x4d) != '\0') {
          uVar4 = 0x209007b;
          goto LAB_103ad12a;
        }
      }
      else {
        if (iVar2 == 3) {
          if (((*(char *)((int)param_1 + 0x4c) == '\0') && (*(char *)((int)param_1 + 0x4d) == '\0'))
             && (*(char *)((int)param_1 + 0x4b) != '\0')) {
            uVar4 = 0x209007a;
          }
          else {
            uVar4 = 0x209007f;
          }
          cVar1 = *(char *)((int)param_1 + 0x4d);
          break;
        }
        if (iVar2 == 4) {
          if (*(char *)((int)param_1 + 0x4d) == '\0') {
            uVar4 = 0x209007a;
          }
          else {
            uVar4 = 0x209007b;
          }
          if (((*(char *)((int)param_1 + 0x4c) == '\0') && (*(char *)((int)param_1 + 0x4d) == '\0'))
             && (*(char *)((int)param_1 + 0x4b) != '\0')) goto LAB_103ad1e8;
          goto LAB_103ad192;
        }
      }
      goto LAB_103acfa0;
    }
    cVar1 = *(char *)((int)param_1 + 0x4d);
    uVar4 = 0x209007a;
    break;
  case 7:
  case 9:
  case 0xb:
  case 0xd:
  case 0xf:
  case 0x10:
  case 0x11:
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x17:
  case 0x19:
  case 0x1a:
  case 0x1b:
  case 0x1d:
    goto code_r0x103ad1f8;
  case 8:
    iVar2 = get_setting_0xc4(*(int *)((int)param_1 + 0x28));
    if (iVar2 != 0) {
      if (iVar2 == 1) {
        uVar4 = 0x209007d;
        uVar3 = 0x2090085;
        goto LAB_103ad1fa;
      }
      if (iVar2 == 2) {
        uVar4 = 0x209007e;
        goto LAB_103ad12a;
      }
      if (iVar2 != 3) {
        if (iVar2 != 4) goto LAB_103ad1fa;
        uVar4 = 0x209007b;
        goto LAB_103ad0b4;
      }
      goto LAB_103acfa0;
    }
    uVar4 = 0x209007c;
    goto LAB_103ad1f2;
  case 10:
LAB_103acfa0:
    uVar4 = 0x209007a;
    goto LAB_103ad1e8;
  case 0xc:
    iVar2 = get_setting_0xc5(*(int *)((int)param_1 + 0x28));
    if (iVar2 == 0) {
      uVar4 = 0x209007a;
    }
    else {
      if (iVar2 != 1) {
        if (iVar2 == 2) {
          uVar4 = 0x209007f;
          uVar3 = 0x2090085;
        }
        goto LAB_103ad1fa;
      }
      uVar4 = 0x209007e;
    }
LAB_103ad192:
    uVar3 = 0x2090086;
    goto LAB_103ad1fa;
  case 0xe:
    iVar2 = get_setting_0xc6(*(int *)((int)param_1 + 0x28));
    if (iVar2 != 0) {
      if (iVar2 == 1) {
        uVar4 = 0x209007c;
LAB_103ad12a:
        uVar3 = 0x2090084;
        goto LAB_103ad1fa;
      }
      if (iVar2 == 2) {
        uVar4 = 0x209007d;
      }
      else {
        if (iVar2 == 3) {
          uVar4 = 0x209007c;
          goto LAB_103ad192;
        }
        if (iVar2 != 4) goto LAB_103acfa0;
        uVar4 = 0x209007f;
      }
LAB_103ad0b4:
      uVar3 = 0x2090083;
      goto LAB_103ad1fa;
    }
    uVar4 = 0x209007c;
    goto LAB_103ad1e8;
  case 0x16:
    uVar4 = 0x209007c;
    goto LAB_103ad1f2;
  case 0x18:
    cVar1 = *(char *)((int)param_1 + 0x4d);
    uVar4 = 0x209007a;
    break;
  case 0x1c:
    cVar1 = *(char *)((int)param_1 + 0x4d);
    uVar4 = 0x209007a;
    break;
  case 0x1e:
    cVar1 = *(char *)((int)param_1 + 0x4d);
    if ((cVar1 == '\0') && (*(char *)((int)param_1 + 0x4c) == '\0')) {
      uVar4 = 0x209007a;
    }
    else {
      uVar4 = 0x209007c;
    }
    break;
  default:
    uVar4 = 0;
    goto code_r0x103ad1f8;
  }
  if (cVar1 == '\0') {
LAB_103ad1e8:
    uVar3 = 0x2090081;
  }
  else {
LAB_103ad1f2:
    uVar3 = 0x2090082;
code_r0x103ad1f8:
  }
LAB_103ad1fa:
  iVar2 = menu_item_register(iVar5,uVar4);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
  iVar2 = menu_item_register(iVar5,uVar3);
  (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(iVar2 + *(short *)(*(int *)(iVar2 + 0xc) + 8),1);
  return;
}
