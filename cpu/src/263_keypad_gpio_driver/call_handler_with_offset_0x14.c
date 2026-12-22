/* @k10d call_handler_with_offset_0x14 @ 0x104febe4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_imgp_c_driver.h"

void call_handler_with_offset_0x14(int param_1)

{
  prime_imgp_c_driver_read_flag_f6((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)));
  return;
}
