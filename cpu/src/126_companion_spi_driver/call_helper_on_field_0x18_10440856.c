/* @k10d call_helper_on_field_0x18_10440856 @ 0x10440856
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the 32-bit value at offset 0x18 of the object pointed to by param_1 to
 *   set_bit_in_pointer_target.
 * summary:
 *   The function dereferences param_1, reads the word at offset 0x18, and forwards it as
 *   the sole argument to set_bit_in_pointer_target. No other operations, side effects, or
 *   state changes are visible in the pseudocode. The role of set_bit_in_pointer_target is
 *   unknown, so the camera subsystem cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gpio_pin_driver.h"

void call_helper_on_field_0x18_10440856(int param_1, uint32_t param_2)
{
  gpio_pin_driver_write_dir((GpioPinDriver *)(void *)(uintptr_t)(*(uint32_t *)(param_1 + 0x18)), (uint32_t)param_2);
  return;
}
