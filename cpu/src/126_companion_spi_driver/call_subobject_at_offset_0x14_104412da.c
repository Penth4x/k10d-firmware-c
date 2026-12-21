/* @k10d call_subobject_at_offset_0x14_104412da @ 0x104412da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gpio_pin_driver.h"

void call_subobject_at_offset_0x14_104412da(int param_1)

{
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  return;
}
