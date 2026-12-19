/* @k10d body_eeprom_editor_on_exit @ 0x1048a0ce
 * name: verified (ROM-verified: cls_105b3998 URA3 Body EEPROM Hex Editor controller, on_exit — triggers SR cal transfer + cleanup)
 * unit: 185_sr_dust_removal (URA3 Body EEPROM Hex Editor controller + ReleaseAgingScreen)
 * purpose:
 *   On-exit handler for cls_105b3998 (URA3 Body EEPROM Hex Editor controller).
 *   Triggers SR cal transfer + cleanup helper.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void body_eeprom_editor_on_exit(cls_105b3998 *param_1)

{
  trigger_sr_cal_transfer_104867c0((int)param_1);
  call_helper_with_second_field_104867ae((int)param_1);
  return;
}
