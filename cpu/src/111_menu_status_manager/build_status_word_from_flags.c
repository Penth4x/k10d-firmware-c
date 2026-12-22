/* @k10d build_status_word_from_flags @ 0x1042eeec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 111_menu_status_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_exposure_table_helper.h"
#include "service_ctrl_mgr.h"
#include "cpucom_status_ctx.h"
#include "cpucom_ctrl_channel.h"
#include "cpucom_status_at_pkt.h"
#include "cpucom_status_channel.h"
#include "service_ctrl.h"
#include "cpucom_svc_channel.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t build_status_word_from_flags(int param_1,uint32_t *param_2)

{
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  cls_105a6eac cStack_10;
  
  get_or_init_heap_block();
  uVar2 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x68))), (int)(1));
  *param_2 = uVar2;
  iVar3 = (uint32_t)(uintptr_t)service_ctrl_mgr_get_instance();
  iVar4 = *(int *)(iVar3 + 4);
  param_2[1] = 0;
  iVar3 = svc_is_script_en_mode_enabled((ServiceCtrl *)(uintptr_t)(iVar4));
  uVar1 = 8;
  if (iVar3 == 0) {
    uVar1 = 0;
  }
  param_2[1] = param_2[1] | uVar1;
  iVar3 = svc_is_write_cf_vndr_enabled((ServiceCtrl *)(uintptr_t)(iVar4));
  uVar1 = 4;
  if (iVar3 == 0) {
    uVar1 = 0;
  }
  param_2[1] = param_2[1] | uVar1;
  iVar3 = svc_is_cfdoor_open_enabled((ServiceCtrl *)(uintptr_t)(iVar4));
  uVar1 = 2;
  if (iVar3 == 0) {
    uVar1 = 0;
  }
  param_2[1] = param_2[1] | uVar1;
  iVar3 = svc_is_debug_mode_enabled((ServiceCtrl *)(uintptr_t)(iVar4));
  param_2[1] = param_2[1] | (uint)(iVar3 != 0);
  uVar2 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x68))), (int)(0x18));
  param_2[2] = uVar2;
  cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10));
  cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0x60)),&cStack_10);
  iVar3 = cpucom_status_at_pkt_get_field((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 0x1b);
  param_2[3] = iVar3;
  iVar3 = cpucom_ctrl_get_flag((CpucomCtrlChannel *)(uintptr_t)((CpucomSvcChannel *)(uintptr_t)(*(uint32_t *)(param_1 + 100))));
  if (iVar3 != 0) {
    param_2[3] = param_2[3] | (uint)DAT_105a66b4/*ROM*/ << (3U - (char)_DAT_105a66b0/*ROM*/ & 0xf);
  }
  iVar3 = cpucom_ctrl_get_busy_flag((CpucomCtrlChannel *)(uintptr_t)((CpucomSvcChannel *)(uintptr_t)(*(uint32_t *)(param_1 + 100))));
  if (iVar3 != 0) {
    param_2[3] = param_2[3] | (uint)DAT_105a66cc/*ROM*/ << (3U - (char)_DAT_105a66c8/*ROM*/ & 0xf);
  }
  uVar2 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x68))), (int)(0x19));
  param_2[4] = uVar2;
  cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 2);
  return 5;
}
