/* @k10d eeprom_svc_clear_iccd_pint @ 0x1046da02
 * name: verified (ROM-verified: Clear I-CCD PINT offset)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Clears the I-CCD PINT offset via OSD draw + 1000ms sleep.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void eeprom_svc_clear_iccd_pint(int param_1)

{
  uint16_t cmd[4];

  forward_event_to_subobject(param_1,1);
  initialize_adjustment_state(param_1,1);
  cmd[0] = 0;
  cmd[1] = 3;
  cmd[2] = 0;
  cmd[3] = 0xff;
  sr_dma_command(param_1,3,1,&DAT_105a90e0/*ROM*/,cmd[1],cmd[3]);
  check_kernel_call_success_10459fea(0x3e8);
}
