/* @k10d si_all_on_screen_on_exit @ 0x1048a89c
 * name: verified (ROM-verified: cls_105b3a84, vtable[4], exit handler)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Handles exit for the SI_ALL_ON Superimpose Screen.
 *   Calls trigger_sr_cal_transfer_104867c0 and call_helper_with_second_field_104867ae.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void si_all_on_screen_on_exit(cls_105b3a84 *param_1)

{
  trigger_sr_cal_transfer_104867c0((int)param_1);
  call_helper_with_second_field_104867ae((int)param_1);
  return;
}
