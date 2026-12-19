/* @k10d query_object_via_temp_buffer_104f1ec2 @ 0x104f1ec2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary object, passes a pointer from param_1 to a helper, then calls
 *   virtual slot 2 with argument 1 and returns the low byte of the result.
 * summary:
 *   Allocates a stack object via cpucom_ae_info_new. Calls cpucom_status_get_pkt_c
 *   with the value at param_1+8 and the new object. Calls virtual slot 2
 *   (cpucom_ae_info_get_field) on the object with argument 1, deletes the object,
 *   and returns the result masked to 8 bits. The specific subsystem role is not
 *   determinable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_ae_info.h"
#include "cpucom_status_channel.h"

uint query_object_via_temp_buffer_104f1ec2(int param_1)

{
  uint uVar1;
  cls_105a6abc acStack_1c [5];
  
  cpucom_ae_info_new((CpucomAeInfo *)(acStack_1c));
  cpucom_status_get_pkt_c((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_1c);
  uVar1 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_1c),1);
  cpucom_ae_info_delete((CpucomAeInfo *)(acStack_1c),2);
  return uVar1 & 0xff;
}
