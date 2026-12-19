/* @k10d eeprom_svc_clear_iccd_pint @ 0x1046da02
 * name: verified (ROM-verified: Clear I-CCD PINT offset)
 * unit: 158_sr_dma_control (Service-Menu ROM/EEPROM SD-Card Dumper & Flasher)
 * purpose:
 *   Clears the I-CCD PINT offset via OSD draw + 1000ms sleep.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void eeprom_svc_clear_iccd_pint(int raw_self)

{
  svc_display_mgr_post_event(raw_self,1);
  initialize_adjustment_state(raw_self,1);
  sr_dma_command(raw_self,3,1,&DAT_105a90e0/*ROM*/,3,0xff);
  check_kernel_call_success_10459fea(0x3e8);
}
