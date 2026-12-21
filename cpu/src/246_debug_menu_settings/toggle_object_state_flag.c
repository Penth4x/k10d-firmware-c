/* @k10d toggle_object_state_flag @ 0x104d88f4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 246_debug_menu_settings (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "sd_activity_led_driver.h"
void toggle_object_state_flag(int param_1,int param_2)

{
  if (param_2 == 0) {
    sd_activity_led_driver_off((SdActivityLedDriver *)(void *)(*(void **)(param_1 + 0x2b68)));
  }
  else if (*(char *)(param_1 + 0x2b6c) == '\0') {
    sd_activity_led_driver_on((SdActivityLedDriver *)(void *)(*(void **)(param_1 + 0x2b68)));
    *(uint8_t *)(param_1 + 0x2b6c) = 1;
  }
  else {
    sd_activity_led_driver_off((SdActivityLedDriver *)(void *)(*(void **)(param_1 + 0x2b68)));
    *(uint8_t *)(param_1 + 0x2b6c) = 0;
  }
  return;
}
