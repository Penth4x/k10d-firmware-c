/* @k10d svc_eeprom_commit_reload @ 0x1046f6a0
 * name: verified (ROM-verified: sync commit/reload body EEPROM via send_cpucom_command_sequence)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Synchronous commit/reload of body EEPROM. Clears done flag, sends CPUCOM command
 *   sequence, sets done flag on success.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

int svc_eeprom_commit_reload(int param_1)

{
  int ok;

  eventflag_clr_flg(svc_obj_get_done_flg(param_1),1);
  ok = send_cpucom_command_sequence_104628be((char *)svc_obj_get_cpucom_drv(param_1),svc_obj_get_listener_cb(param_1));
  if (ok != 0) {
    twai_flg_obj(svc_obj_get_done_flg(param_1),1,(void *)0x0,_DAT_105a2af0/*ROM*/);
  }
  return ok;
}
