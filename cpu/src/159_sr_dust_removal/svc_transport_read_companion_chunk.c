/* @k10d svc_transport_read_companion_chunk @ 0x1046f01e
 * name: verified (ROM-verified: sync read companion memory/ROM chunk)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Synchronous read of a companion memory/ROM chunk via CPUCOM. Clears done flag,
 *   reads sensor data, sets done flag on success.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

int svc_transport_read_companion_chunk(int param_1,void *param_2)

{
  int ok;

  eventflag_clr_flg(svc_obj_get_done_flg(param_1),1);
  ok = cpucom_svc_read_companion_chunk((int *)svc_obj_get_cpucom_drv(param_1),svc_obj_get_listener_cb(param_1),(int *)param_2);
  if (ok != 0) {
    twai_flg_obj(svc_obj_get_done_flg(param_1),1,(void *)0x0,_DAT_105a2af0/*ROM*/);
  }
  return ok;
}
