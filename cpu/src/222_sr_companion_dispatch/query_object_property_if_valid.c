/* @k10d query_object_property_if_valid @ 0x104b94b2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 222_sr_companion_dispatch (unit names are model-proposed)
 * purpose:
 *   Checks a condition on an object, and if true, queries a property via a virtual call and
 *   returns the result.
 * summary:
 *   The function first calls set_pointer_and_clear_flag with pointers to offsets 0x2c and 4
 *   of the input object. If this check passes, it instantiates a temporary object
 *   (cls_105a6abc), passes it to cpucom_status_get_pkt_c along with a value from
 *   offset 0x1c of the input object. It then retrieves a value from get_or_init_heap_block,
 *   calls virtual slot 2 of the temporary object (cpucom_ae_info_get_field) with
 *   argument 0x17, and combines the results via a function pointer at 0x1045b0aa. Finally,
 *   it calls delete_signal_semaphore and deletes the temporary object. The return value is
 *   either 8 (if the initial check fails) or the result of the property query.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_ae_info.h"
#include "cpucom_status_channel.h"

uint32_t query_object_property_if_valid(int param_1)

{
  bool bVar2;
  uint uVar1;
  uint32_t uVar3;
  cls_105a6abc acStack_1c [5];
  
  bVar2 = set_pointer_and_clear_flag((int *)(param_1 + 0x2c),(char *)(param_1 + 4));
  uVar3 = 8;
  if (bVar2) {
    cpucom_ae_info_new((CpucomAeInfo *)(acStack_1c));
    cpucom_status_get_pkt_c((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0x1c)),acStack_1c);
    uVar3 = get_or_init_heap_block();
    uVar1 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_1c),0x17);
    uVar3 = FUN_1045b0aa((uint32_t)(uVar3), (uint32_t)(uVar1 & 0xff));
    delete_signal_semaphore((int *)(param_1 + 0x2c));
    cpucom_ae_info_delete((CpucomAeInfo *)(acStack_1c),2);
  }
  return uVar3;
}
