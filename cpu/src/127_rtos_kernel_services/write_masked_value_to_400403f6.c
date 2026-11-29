/* @k10d write_masked_value_to_400403f6 @ 0x10452a68
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void write_masked_value_to_400403f6(uint32_t irq_base, ushort irq_status)
{
  /* Mask IRQ status with 0xb802 (selects bits 1, 11-13, 15) and write to HW reg 0x400403f6. */
  _DAT_400403f6 = irq_status & 0xb802;
  return;
}
