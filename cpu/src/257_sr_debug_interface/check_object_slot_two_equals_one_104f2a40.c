/* @k10d check_object_slot_two_equals_one_104f2a40 @ 0x104f2a40
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary cls_105a6b04 object, passes it to a helper with a field from
 *   param_1, and returns whether its slot-2 method returns 1.
 * summary:
 *   Allocates a stack instance of cls_105a6b04 via cpucom_af_info_new. Calls
 *   cpucom_status_get_pkt_d with the value at param_1+8 and the new object. Then
 *   invokes virtual slot 2 (cpucom_af_info_get_field) on the object with argument 2,
 *   deletes the object, and returns true if the slot-2 result equals 1. The specific camera
 *   subsystem is not identifiable from the available callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_af_info.h"
#include "cpucom_status_channel.h"

bool check_object_slot_two_equals_one_104f2a40(int param_1)

{
  int iVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  iVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),2);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return iVar1 == 1;
}
