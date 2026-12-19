/* @k10d si_all_on_screen_on_enter @ 0x1048a868
 * name: verified (ROM-verified: cls_105b3a84, vtable[3], enter handler)
 * unit: 186_sr_calibration_ui (URA3 Body EEPROM Hex Editor + SI_ALL_ON Superimpose Screen)
 * purpose:
 *   Initializes the SI_ALL_ON Superimpose Screen on enter.
 *   Calls set_two_fields_to_four and enable_display_output, then zeros +0x68 and sets +0x60 flag.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105b3a84 * si_all_on_screen_on_enter(cls_105b3a84 *param_1)

{
  set_two_fields_to_four((int)param_1);
  enable_display_output(param_1);
  param_1->field_0x68 = 0;
  set_flg_obj(&((uint32_t *)&(param_1->field_0x60))[0], 0x1);
  return param_1;
}
