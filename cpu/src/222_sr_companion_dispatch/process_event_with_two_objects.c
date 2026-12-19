/* @k10d process_event_with_two_objects @ 0x104b91a6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Constructs two temporary objects, computes a result via helper calls, and dispatches an
 *   event if the result is non-zero.
 * summary:
 *   The function first checks a condition using set_pointer_and_clear_flag. If true, it
 *   instantiates two objects (cls_105a6abc and cls_105a6d8c), calls virtual methods on
 *   them, and passes the results to lookup_aperture_value_index. It then calls
 *   forward_with_mode_three with the computed result; if that returns non-zero, it calls
 *   twai_flg_obj. Finally, it cleans up the temporary objects and calls
 *   delete_signal_semaphore.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_body_status.h"
#include "cpucom_ae_info.h"
#include "cpucom_status_channel.h"
#include "cpucom_disp_channel.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int process_event_with_two_objects(int param_1,int param_2,uint param_3,int param_4)

{
  bool bVar3;
  uint uVar1;
  uint32_t uVar2;
  int iVar4;
  uint8_t *puVar5;
  uint8_t auStack_70 [8];
  uint8_t auStack_3a[2];
  cls_105a6abc acStack_38 [5];
  cls_105a6d8c acStack_24 [7];
  
  puVar5 = auStack_70;
  bVar3 = set_pointer_and_clear_flag((int *)(param_1 + 0x2c),(char *)(param_1 + 4));
  iVar4 = 0;
  if (bVar3) {
    cpucom_ae_info_new((CpucomAeInfo *)(acStack_38));
    cpucom_status_get_pkt_c((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0x1c)),acStack_38);
    iVar4 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_38),0x13);
    cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
    cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0x1c)),acStack_24);
    uVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 3);
    uVar2 = get_or_init_heap_block();
    puVar5[3] = param_2 != 0;
    puVar5[7] = (char)iVar4;
    uVar1 = lookup_aperture_value_index(uVar2,param_3,param_4,uVar1 & 0xff,puVar5[3],puVar5[7]);
    auStack_3a[0] = (char)uVar1;
    auStack_3a[1] = param_2 != 0;
    eventflag_clr_flg((uint32_t *)(param_1 + 0x24),1);
    iVar4 = cpucom_disp_send_cmd_0x2f(*(CpucomDispChannel **)(param_1 + 0x18),(char *)(param_1 + 4),3,&auStack_3a[0]);
    if (iVar4 != 0) {
      twai_flg_obj((uint32_t *)(param_1 + 0x24),1,(void *)0x0,_DAT_105a2af0/*ROM*/);
    }
    delete_signal_semaphore((int *)(param_1 + 0x2c));
    cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
    cpucom_ae_info_delete((CpucomAeInfo *)(acStack_38),2);
  }
  return iVar4;
}
