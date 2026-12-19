/* @k10d check_object_slot_two_equals_one_104f2ad8 @ 0x104f2ad8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary cls_105a6b04 object, invokes its virtual slot 2 with a value from
 *   param_1, and returns whether the result equals 1.
 * summary:
 *   Allocates a stack instance of cls_105a6b04 via cpucom_af_info_new. Calls
 *   cpucom_status_get_pkt_d passing the integer at param_1+8 and the new object. Then
 *   calls cpucom_af_info_get_field (virtual slot 2 of cls_105a6b04) with the object
 *   and argument 4. Deletes the temporary object and returns true if the slot-2 result was
 *   exactly 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_af_info.h"
#include "cpucom_status_channel.h"

bool check_object_slot_two_equals_one_104f2ad8(int param_1)

{
  int iVar1;
  cls_105a6b04 acStack_18 [4];
  
  cpucom_af_info_new((CpucomAfInfo *)(acStack_18));
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  iVar1 = cpucom_af_info_get_field((CpucomAfInfo *)(acStack_18),4);
  cpucom_af_info_delete((CpucomAfInfo *)(acStack_18),2);
  return iVar1 == 1;
}
