/* @k10d lens_fw_update_state_transition @ 0x1053652c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"
#include "service_ctrl.h"

uint32_t * lens_fw_update_state_transition(uint32_t *param_1,int *param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint8_t *puVar4;
  uint16_t *puVar4_h;
  uint32_t auStack_20[3];
  
  puVar4 = (uint8_t *)auStack_20;
  
  puVar4_h = (uint16_t *)auStack_20;
  iVar1 = (((vtbl_entry*)(*param_2))[3].fn)((int)((vtbl_entry*)(*param_2))[3].adj + (int)param_2,2);
  if (iVar1 != 0) {
    return (uint32_t *)0x0;
  }
  if ((*(char *)(param_1 + 0x13) == '\0') && (*(char *)((int)param_1 + 0x4d) == '\0')) {
    iVar1 = (((vtbl_entry*)(*param_2))[4].fn)((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,10);
    if (iVar1 != 0) {
      *(uint8_t *)(param_1 + 0x13) = 1;
      svc_lens_fw_set_mode_0_or_1((ServiceCtrl *)(uintptr_t)(*param_1),1);
      uVar3 = 0x10621cc0;
      puVar4_h[1] = 7;
      puVar4_h[3] = 0xff;
      puVar4[0xb] = 0;
      uVar2 = 4;
      goto LAB_1053670a;
    }
    iVar1 = (((vtbl_entry*)(*param_2))[4].fn)((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,9);
    if (iVar1 == 0) {
      return param_1;
    }
    *(uint8_t *)((int)param_1 + 0x4d) = 1;
    svc_lens_fw_set_mode_0_or_2((ServiceCtrl *)(uintptr_t)(*param_1),1);
    uVar3 = 0x10621ccc;
    puVar4_h[1] = 7;
    puVar4_h[3] = 0xff;
    puVar4[0xb] = 0;
  }
  else if ((*(char *)(param_1 + 0x13) == '\0') && (*(char *)((int)param_1 + 0x4d) != '\0')) {
    iVar1 = (((vtbl_entry*)(*param_2))[3].fn)((int)((vtbl_entry*)(*param_2))[3].adj + (int)param_2,9);
    if (iVar1 == 0) {
      return param_1;
    }
    *(uint8_t *)((int)param_1 + 0x4d) = 0;
    svc_lens_fw_set_mode_0_or_2((ServiceCtrl *)(uintptr_t)(*param_1),0);
    uVar3 = 0x10621cd8;
    puVar4_h[1] = 7;
    puVar4_h[3] = 0xff;
    puVar4[0xb] = 0;
  }
  else {
    if ((*(char *)(param_1 + 0x13) != '\0') && (*(char *)((int)param_1 + 0x4d) == '\0')) {
      iVar1 = (((vtbl_entry*)(*param_2))[3].fn)((int)((vtbl_entry*)(*param_2))[3].adj + (int)param_2,10);
      if (iVar1 == 0) {
        return param_1;
      }
      *(uint8_t *)(param_1 + 0x13) = 0;
      svc_lens_fw_set_mode_0_or_1((ServiceCtrl *)(uintptr_t)(*param_1),0);
      uVar3 = 0x10621ce4;
      puVar4_h[1] = 7;
      puVar4_h[3] = 0xff;
      puVar4[0xb] = 0;
      uVar2 = 4;
      goto LAB_1053670a;
    }
    *(uint8_t *)(param_1 + 0x13) = 1;
    *(uint8_t *)((int)param_1 + 0x4d) = 0;
    svc_lens_fw_set_mode_0_or_1((ServiceCtrl *)(uintptr_t)(*param_1),0);
    svc_lens_fw_set_mode_0_or_2((ServiceCtrl *)(uintptr_t)(*param_1),0);
    puVar4_h[1] = 7;
    puVar4_h[3] = 0xff;
    puVar4[0xb] = 0;
    svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),4,7,(byte *)0x10621cf0,puVar4_h[1],puVar4_h[3],puVar4[0xb]);
    uVar3 = 0x10621cfc;
    puVar4_h[1] = 7;
    puVar4_h[3] = 0xff;
    puVar4[0xb] = 0;
  }
  uVar2 = 5;
LAB_1053670a:
  svc_screen_draw_text((SvcScreenBase *)(uintptr_t)((int)param_1),uVar2,7,(void*)(uVar3),puVar4_h[1],puVar4_h[3],
               puVar4[0xb]);
  return param_1;
}
