/* @k10d call_helper_with_field_at_offset_0x10_1044003a @ 0x1044003a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the 32-bit value at param_1+0x10 to set_bit_in_pointer_target and returns.
 * summary:
 *   A one-line wrapper that dereferences the field at offset 0x10 of the object pointed to
 *   by param_1 and forwards it as the sole argument to set_bit_in_pointer_target. No other
 *   side effects are visible in this function. The role of set_bit_in_pointer_target is
 *   unknown, so the camera subsystem cannot be inferred.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gpio_pin_driver.h"

void call_helper_with_field_at_offset_0x10_1044003a(int param_1, uint32_t param_2)
{
  gpio_pin_driver_write_dir((GpioPinDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)), (uint32_t)param_2);
  return;
}
