/* @k10d call_subroutine_on_field_0x18_10441430 @ 0x10441430
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x18 of param_1 to set_flag2_with_notify and
 *   returns.
 * summary:
 *   The function dereferences param_1 + 0x18 and forwards that value as the sole argument
 *   to set_flag2_with_notify. No other operations, side effects, or state changes are
 *   visible in the pseudocode. The role of set_flag2_with_notify is unknown, so the camera
 *   subsystem cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gpio_pin_driver.h"

void call_subroutine_on_field_0x18_10441430(int param_1)

{
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x18)));
  return;
}
