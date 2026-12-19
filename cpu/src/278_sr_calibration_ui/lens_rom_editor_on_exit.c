/* @k10d lens_rom_editor_on_exit @ 0x1051fa00
 * LENS ROM READ/WRITE Hex Editor on exit: trigger SR cal transfer, call helper.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void lens_rom_editor_on_exit(cls_105d6fa0 *raw_self)

{
  trigger_sr_cal_transfer_104867c0((int)raw_self);
  call_helper_with_second_field_104867ae((int)raw_self);
}
