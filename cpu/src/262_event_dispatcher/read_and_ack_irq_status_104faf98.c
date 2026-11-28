/* @k10d read_and_ack_irq_status_104faf98 @ 0x104faf98
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 262_event_dispatcher (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t read_and_ack_irq_status_104faf98(cls_105d4190 *irq_obj)

{
  uint raw_status;
  uint mask;
  uint32_t result;

  raw_status = read_mmio_word_and_mask_bits_10452a12(irq_obj->field_0x108);
  write_masked_value_to_mmio_10452a24(irq_obj->field_0x108, raw_status);
  mask = read_mmio_word_and_mask_bits_10452a00(irq_obj->field_0x108);
  raw_status = raw_status & mask & 0xffff;
  if (raw_status == 0) {
    result = 0;
  }
  else {
    result = event_dispatcher(irq_obj, -0x7fffffe8, raw_status);
  }
  return result;
}
