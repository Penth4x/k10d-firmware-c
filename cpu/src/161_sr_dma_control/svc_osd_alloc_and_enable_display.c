/* @k10d svc_osd_alloc_and_enable_display @ 0x10470048
 * ServiceCtrl: allocates two 0x96000-byte OSD buffers, configures display, enables output.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_osd_alloc_and_enable_display(int param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  int iVar3;
  
  pvVar1 = (void *)get_system_heap();
  uVar2 = mempool_get_block(pvVar1,(void *)0x96000,0);
  *(uint32_t *)(param_1 + 0x24) = uVar2;
  pvVar1 = (void *)get_system_heap();
  iVar3 = mempool_get_block(pvVar1,(void *)0x96000,0);
  *(int *)(param_1 + 0x28) = iVar3;
  if ((*(int *)(param_1 + 0x24) != 0) && (iVar3 != 0)) {
    sr_state_machine(*(int *)(param_1 + 0x20),*(int *)(param_1 + 0x24),iVar3);
    sr_enable_channels(*(uint32_t *)(param_1 + 0x20),0x7fff);
    sr_cal_transfer(*(uint32_t *)(param_1 + 0x20),*(uint32_t *)(param_1 + 0x24),1);
    sr_cal_transfer(*(uint32_t *)(param_1 + 0x20),*(uint32_t *)(param_1 + 0x28),0);
    iVar3 = svc_is_debug_mode_enabled(param_1);
    if (iVar3 == 0) {
      uVar2 = svc_is_debug_mode_enabled(param_1);
      iVar3 = 0;
    }
    else {
      uVar2 = svc_is_debug_mode_enabled(param_1);
      iVar3 = 2;
    }
    svc_menu_display_dispatch(param_1,iVar3,uVar2,__frv_reg_unset(7));
    display_output_enable(*(uint32_t *)(param_1 + 0x20));
    check_kernel_call_success_10459fea(0x1388);
    deactivate_display_state(*(int *)(param_1 + 0x20));
  }
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,*(void **)(param_1 + 0x24));
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,*(void **)(param_1 + 0x28));
  *(uint32_t *)(param_1 + 0x24) = 0;
  *(uint32_t *)(param_1 + 0x28) = 0;
  return;
}
