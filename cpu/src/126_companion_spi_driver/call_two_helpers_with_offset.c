/* @k10d call_two_helpers_with_offset @ 0x1043ebd4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls an unnamed helper then invokes virtual slot 2 on an object at param_1+8.
 * summary:
 *   The function takes a single pointer argument, first calls
 *   clear_bit_5_of_word_at_offset_0x2c with no arguments, then calls irq_source_slot_dispatch
 *   (virtual method slot 2 of class cls_1059e408) passing param_1 + 8. No local state is
 *   modified and no return value is produced.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_dispatcher.h"

void call_two_helpers_with_offset(cls_105a09fc *param_1,uint32_t param_2)

{
  clear_bit_5_of_word_at_offset_0x2c((int)(param_1)/* B-3: stock r4 = param_1 */);
  irq_source_slot_dispatch((IrqSourceSlot *)&param_1->field_0x8,param_2);
  return;
}
