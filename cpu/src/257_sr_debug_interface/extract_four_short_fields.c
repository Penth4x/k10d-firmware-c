/* @k10d extract_four_short_fields @ 0x104f3230
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_status_channel.h"

void extract_four_short_fields(int param_1,uint16_t *param_2)

{
  uint32_t uVar1;
  cls_105a6b94 acStack_2c [9];
  
  cls_105a6b94_new(acStack_2c);
  cpucom_status_get_pkt_t((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_2c);
  uVar1 = read_two_byte_value_at_offset_1045f6ea(acStack_2c,0);
  *param_2 = (short)uVar1;
  uVar1 = read_two_byte_value_at_offset_1045f6ea(acStack_2c,1);
  param_2[1] = (short)uVar1;
  uVar1 = read_two_byte_value_at_offset_1045f6ea(acStack_2c,6);
  param_2[2] = (short)uVar1;
  uVar1 = read_two_byte_value_at_offset_1045f6ea(acStack_2c,7);
  param_2[3] = (short)uVar1;
  cls_105a6b94_delete(acStack_2c,2);
  return;
}
