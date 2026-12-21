/* @k10d call_helper_on_field_0x10_1043ffe0 @ 0x1043ffe0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x10 of the object in param_1 to a single helper
 *   function.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes that value as the sole argument to
 *   clear_flag3_with_notify. It performs no other operations and returns void. The role of
 *   the callee and the object layout are unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gpio_pin_driver.h"

void call_helper_on_field_0x10_1043ffe0(int param_1)

{
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  return;
}
