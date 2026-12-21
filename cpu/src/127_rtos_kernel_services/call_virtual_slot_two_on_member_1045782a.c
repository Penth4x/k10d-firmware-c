/* @k10d call_virtual_slot_two_on_member_1045782a @ 0x1045782a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 2 of the object at offset 8 of the given pointer.
 * summary:
 *   Takes a pointer in param_1, adds 8 to reach a member object, and calls its virtual
 *   method slot 2 (cls_1059e408). No other side effects are visible in this wrapper.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_dispatcher.h"

void call_virtual_slot_two_on_member_1045782a(cls_105a28b4 *param_1,uint32_t param_2)

{
  irq_source_slot_dispatch((IrqSourceSlot *)&param_1->field_0x8,param_2);
  return;
}
