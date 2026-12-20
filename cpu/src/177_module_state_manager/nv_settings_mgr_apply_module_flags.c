/* @k10d nv_settings_mgr_apply_module_flags @ 0x10483ce0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void nv_settings_mgr_apply_module_flags(void *param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int uStack_c;
  
  iVar3 = 0;
  uStack_c = 5;
  iVar2 = 0;
  do {
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[4].fn)
                ((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,*(uint32_t *)(param_2 + iVar2));
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar3 + 1);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[4].fn)
                ((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,*(uint32_t *)(param_2 + iVar2 + 4))
      ;
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar3 + 2);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[4].fn)
                ((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,*(uint32_t *)(param_2 + iVar2 + 8))
      ;
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar3 + 3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[4].fn)
                ((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,
                 *(uint32_t *)(param_2 + iVar2 + 0xc));
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar3 + 4);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[4].fn)
                ((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,
                 *(uint32_t *)(param_2 + iVar2 + 0x10));
    }
    iVar3 = iVar3 + 5;
    uStack_c = uStack_c + -1;
    iVar2 = iVar2 + 0x14;
  } while (-1 < uStack_c);
  return;
}
