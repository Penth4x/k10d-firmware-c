/* @k10d call_helper_on_field_0x20_10443ea8 @ 0x10443ea8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x20 of param_1 to clear_flag2_with_notify.
 * summary:
 *   The function dereferences param_1 + 0x20 and forwards that value as the sole argument
 *   to clear_flag2_with_notify. No other operations, side effects, or state changes are
 *   visible in the pseudocode. The role of clear_flag2_with_notify is unknown, so the
 *   camera subsystem cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gpio_pin_driver.h"

void call_helper_on_field_0x20_10443ea8(int param_1)

{
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x20)));
  return;
}
