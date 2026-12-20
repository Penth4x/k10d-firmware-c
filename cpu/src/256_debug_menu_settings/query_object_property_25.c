/* @k10d query_object_property_25 @ 0x104f1b16
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_button_status.h"
#include "cpucom_status_channel.h"

uint8_t query_object_property_25(int param_1)

{
  uint8_t uVar1;
  cls_105a705c acStack_18 [4];
  
  cpucom_button_status_new((CpucomButtonStatus *)(uintptr_t)(acStack_18));
  cpucom_status_get_pkt_a((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  uVar1 = cpucom_button_status_get_field((CpucomButtonStatus *)(uintptr_t)((int)(acStack_18)), (int)(0x19));
  cpucom_button_status_delete((CpucomButtonStatus *)(uintptr_t)(acStack_18), 2);
  return uVar1;
}
