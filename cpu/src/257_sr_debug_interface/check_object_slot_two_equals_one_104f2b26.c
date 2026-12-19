/* @k10d check_object_slot_two_equals_one_104f2b26 @ 0x104f2b26
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Creates a temporary cls_105a6b04 object, invokes its virtual slot 2 with argument 5,
 *   and returns whether the result equals 1.
 * summary:
 *   Allocates a stack instance of cls_105a6b04 via cls_105a6b04_new. Calls
 *   cpucom_status_get_pkt_d with the value at param_1+8 and the new object, then
 *   invokes virtual slot 2 (extract_field_from_param_table) on the object with argument 5.
 *   Deletes the object and returns true if the slot-2 result was exactly 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_status_channel.h"

bool check_object_slot_two_equals_one_104f2b26(int param_1)

{
  int iVar1;
  cls_105a6b04 acStack_18 [4];
  
  cls_105a6b04_new(acStack_18);
  cpucom_status_get_pkt_d((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_18);
  iVar1 = extract_field_from_param_table(acStack_18,5);
  cls_105a6b04_delete(acStack_18,2);
  return iVar1 == 1;
}
