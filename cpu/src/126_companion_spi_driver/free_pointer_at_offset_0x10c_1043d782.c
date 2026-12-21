/* @k10d free_pointer_at_offset_0x10c_1043d782 @ 0x1043d782
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Frees the pointer stored at offset 0x10c of the given object if it is non-null.
 * summary:
 *   Checks the pointer at param_1 + 0x10c; if non-null, passes it to clear_flag_with_notify
 *   (likely a free/destroy helper) and returns. No other side effects are visible.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gpio_pin_driver.h"

void free_pointer_at_offset_0x10c_1043d782(int param_1)

{
  if (*(void **)(param_1 + 0x10c) != 0) {
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10c)));
  }
  return;
}
