/* @k10d read_two_values_from_object_1042b964 @ 0x1042b964
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_exposure_table_helper.h"
#include "cpucom_af_info.h"
#include "cpucom_status_channel.h"

uint32_t read_two_values_from_object_1042b964(int param_1,int *param_2)

{
  int iVar1;
  cls_105a6b04 acStack_18 [4];
  
  get_or_init_heap_block();
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  iVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),0);
  *param_2 = iVar1;
  iVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),3);
  param_2[1] = iVar1;
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return 2;
}
