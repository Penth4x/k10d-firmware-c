/* @k10d call_virtual_slot_two_on_member_10456f82 @ 0x10456f82
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 2 of the object stored at offset 8 of the given object
 *   pointer.
 * summary:
 *   Takes an object pointer in param_1, loads the member at offset 8, and dispatches a
 *   virtual call to slot 2 of class cls_1059e408 via irq_source_slot_dispatch. It is a thin
 *   one-line wrapper that forwards to a single virtual method on a sub-object. No other
 *   side effects or globals are touched.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_dispatcher.h"

void call_virtual_slot_two_on_member_10456f82(cls_105a27a8 *param_1,uint32_t param_2)

{
  irq_source_slot_dispatch((IrqSourceSlot *)&param_1->field_0x8,param_2);
  return;
}
