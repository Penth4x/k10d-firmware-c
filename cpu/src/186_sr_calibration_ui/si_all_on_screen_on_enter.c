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
#include "lens_rom_ui.h"

cls_105b3a84 * si_all_on_screen_on_enter(cls_105b3a84 *raw_self)

{
  SvcTaskScreen *self = (SvcTaskScreen *)(void *)raw_self;

  set_two_fields_to_four((int)raw_self);
  enable_display_output(raw_self);
  self->done_flag = 0;
  set_flg_obj(self->wake_flg, 0x1);
  return raw_self;
}
