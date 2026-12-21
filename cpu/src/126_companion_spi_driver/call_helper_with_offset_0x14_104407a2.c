/* @k10d call_helper_with_offset_0x14_104407a2 @ 0x104407a2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the value at param_1+0x14 to a single helper function.
 * summary:
 *   The function dereferences the 4-byte field at offset 0x14 of the object pointed to by
 *   param_1 and passes it as the sole argument to set_bit_in_pointer_target. No other
 *   operations, side effects, or state modifications are visible in the pseudocode. The
 *   role of the callee and the object structure are unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gpio_pin_driver.h"

void call_helper_with_offset_0x14_104407a2(int param_1, uint32_t param_2)
{
  gpio_pin_driver_write_dir((GpioPinDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), (uint32_t)param_2);
  return;
}
