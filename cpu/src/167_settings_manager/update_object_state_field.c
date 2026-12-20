/* @k10d update_object_state_field @ 0x10473b22
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 167_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_settings_proxy.h"

uint32_t update_object_state_field(int param_1,int param_2,void *param_3,uint32_t param_4)

{
  uint32_t uVar1;
  int iVar2;
  uint16_t uVar4;
  int *piVar3;
  
  if (*(short *)((int)param_3 + 2) == 0) {
    uVar1 = call_with_offset_c_field_10476678(*(int *)(param_1 + 8));
    iVar2 = dcf_settings_proxy_get_instance();
    iVar2 = dcf_settings_proxy_get_file_num((DcfSettingsProxy *)(uintptr_t)iVar2);
    if ((*(char *)(param_2 + 8) == '\0') || (iVar2 == 9999)) {
      *(short *)((int)param_3 + 2) = (short)uVar1;
    }
    else {
      uVar4 = FUN_104732da((int)(uVar1), (int)(iVar2 + 1U & 0xffff));
      *(uint16_t *)((int)param_3 + 2) = uVar4;
    }
    uVar1 = 1;
    if (*(short *)((int)param_3 + 2) == 0) {
      uVar1 = 0;
    }
  }
  else {
    piVar3 = (int *)call_subroutine_with_offset_c_104766ae(*(int *)(param_1 + 8),(uint32_t)*(uint16_t *)((int)param_3 + 2));
    if (piVar3 == (int *)0x0) {
      uVar1 = 1;
    }
    else {
      iVar2 = (((vtbl_entry*)(*piVar3))[3].fn)((int)((vtbl_entry*)(*piVar3))[3].adj + (int)piVar3,param_4);
      uVar1 = 1;
      if (iVar2 != 0) {
        uVar1 = 0;
      }
    }
  }
  return uVar1;
}
