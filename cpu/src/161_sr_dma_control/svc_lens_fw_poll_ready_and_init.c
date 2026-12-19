/* @k10d svc_lens_fw_poll_ready_and_init @ 0x10470784
 * ServiceCtrl: enters diag service mode, polls bit 8 on +0x30 up to 64x16ms, calls 1046312e on +0x2c.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t svc_lens_fw_poll_ready_and_init(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  bool bVar4;
  cls_105a6eac cStack_10;
  
  bVar4 = false;
  svc_diag_ctrl_enter_service_mode((uint32_t)param_1);
  iVar3 = 0;
  do {
    cls_105a6eac_new(&cStack_10);
    copy_four_bytes_from_struct_field_1045e59a(*(int *)(param_1 + 0x30),&cStack_10);
    iVar1 = test_field_bit_or_nonzero(&cStack_10,8);
    if (iVar1 != 0) {
      cls_105a6eac_delete(&cStack_10,2);
      bVar4 = true;
      break;
    }
    check_kernel_call_success_10459fea(0x10);
    cls_105a6eac_delete(&cStack_10,2);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x40);
  uVar2 = 0;
  if (bVar4) {
    uVar2 = call_helper_with_fixed_args_1046312e(*(int **)(param_1 + 0x2c));
  }
  return uVar2;
}
