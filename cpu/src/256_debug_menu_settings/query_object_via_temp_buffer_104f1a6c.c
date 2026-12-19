/* @k10d query_object_via_temp_buffer_104f1a6c @ 0x104f1a6c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Creates a temporary cls_105a6d8c object, passes it to cpucom_status_get_pkt_b with a
 *   field from param_1, then calls virtual slot 2 on the temp object and returns the
 *   result.
 * summary:
 *   Allocates a stack-local cls_105a6d8c instance via cpucom_body_status_new. Calls
 *   cpucom_status_get_pkt_b with the value at param_1+8 and the new object as arguments.
 *   Then invokes virtual method slot 2 (cpucom_body_status_get_field) on the
 *   temporary object with argument 9, capturing the return value. Finally deletes the
 *   temporary object and returns the captured value. The role of cpucom_status_get_pkt_b
 *   and the meaning of the constant 9 are unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_body_status.h"
#include "cpucom_status_channel.h"

int query_object_via_temp_buffer_104f1a6c(int param_1)

{
  int iVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 9);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return iVar1;
}
