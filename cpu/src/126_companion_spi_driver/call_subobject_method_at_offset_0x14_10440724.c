/* @k10d call_subobject_method_at_offset_0x14_10440724 @ 0x10440724
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gpio_pin_driver.h"

void call_subobject_method_at_offset_0x14_10440724(void *subobj)

{
  // pointer member at offset 0x14 of the subobject, forwarded as the callee's 1st arg
  void *flag3_target = *(void **)((int)subobj + 0x14);
  gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)flag3_target);
  return;
}
