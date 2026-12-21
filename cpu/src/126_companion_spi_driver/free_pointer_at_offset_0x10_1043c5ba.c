/* @k10d free_pointer_at_offset_0x10_1043c5ba @ 0x1043c5ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gpio_pin_driver.h"

void free_pointer_at_offset_0x10_1043c5ba(int param_1)

{
  if (*(void **)(param_1 + 0x10) != 0) {
    gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  }
  return;
}
