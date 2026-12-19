/* @k10d si_all_on_screen_on_event @ 0x1048a832
 * name: verified (ROM-verified: cls_105b3a84, vtable[2], mode change event handler)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Handles mode change events for the SI_ALL_ON Superimpose Screen.
 *   If param_2 is 2 and a specific byte at offset 0x1a is non-zero, returns NULL.
 *   If param_2 is 1, sets a byte at offset 0x31 to 1 and calls 0x10470040 with the object pointer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lens_rom_ui.h"

cls_105b3a84 * si_all_on_screen_on_event(cls_105b3a84 *param_1,int param_2)

{
  volatile uint8_t *exit_flag = si_all_on_screen_get_exit_flag((void *)param_1);
  uint8_t *done_ptr = si_all_on_screen_get_done_flag((void *)param_1);

  if (param_2 == 2) {
    if (*done_ptr != '\0') {
      param_1 = (cls_105b3a84 *)0x0;
    }
  }
  else if (param_2 == 1) {
    *exit_flag = 1;
    svc_superimpose_test_cancel((int)(param_1->field_0x0));
  }
  return param_1;
}
