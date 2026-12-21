/* @k10d call_virtual_slot_two_on_member_10450f5c @ 0x10450f5c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 2 of the object at offset 8 of the given pointer.
 * summary:
 *   Takes a pointer in param_1, adds 8 to reach a member object, and calls its virtual
 *   method slot 2 (class cls_1059e408). The function is a thin one-line wrapper with no
 *   other side effects. The camera subsystem role of the target member is not determinable
 *   from this code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_dispatcher.h"

void call_virtual_slot_two_on_member_10450f5c(cls_105a20cc *param_1,uint32_t param_2)

{
  irq_source_slot_dispatch((IrqSourceSlot *)&param_1->field_0x8,param_2);
  return;
}
