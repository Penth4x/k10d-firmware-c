/* @k10d call_helper_if_flag_set_1043ee5c @ 0x1043ee5c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gpio_pin_driver.h"

void call_helper_if_flag_set_1043ee5c(int param_1, uint32_t param_x1)
{
  if (*(int *)(param_1 + 0x14) != 0) {
    gpio_pin_driver_write_data((GpioPinDriver *)(void *)(uintptr_t)((uint32_t)(*(uint32_t *)((uint8_t *)param_1 + 0x14))), (uint32_t)param_x1);
  }
  return;
}
