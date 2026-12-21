/* @k10d call_helper_and_return_three @ 0x104af9b4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t usb_msc_bot_fsm_finish_to_csw(int param_1)

{
  usb_msc_bot_fsm_send_csw(param_1);
  return 3;
}
