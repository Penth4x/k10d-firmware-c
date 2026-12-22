/* @k10d extract_three_values_from_object @ 0x1042a27e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_exposure_table_helper.h"
#include "cpucom_strobe_info.h"
#include "cpucom_status_channel.h"

uint32_t extract_three_values_from_object(int param_1,int *param_2)

{
  int iVar1;
  cls_105a6ef4 acStack_28 [8];
  
  get_or_init_heap_block();
  cpucom_strobe_info_new((CpucomStrobeInfo *)(uintptr_t)(acStack_28));
  cpucom_status_get_pkt_gi((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),acStack_28);
  iVar1 = cpucom_strobe_info_get_field((CpucomStrobeInfo *)(uintptr_t)(acStack_28), 0);
  *param_2 = iVar1;
  iVar1 = cpucom_strobe_info_get_field((CpucomStrobeInfo *)(uintptr_t)(acStack_28), 5);
  param_2[1] = iVar1;
  iVar1 = cpucom_strobe_info_get_field((CpucomStrobeInfo *)(uintptr_t)(acStack_28), 8);
  param_2[2] = iVar1;
  cpucom_strobe_info_delete((CpucomStrobeInfo *)(uintptr_t)(acStack_28), 2);
  return 3;
}
