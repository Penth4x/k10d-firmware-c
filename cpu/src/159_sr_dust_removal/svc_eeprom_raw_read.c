/* @k10d svc_eeprom_raw_read @ 0x1046f362
 * name: verified (ROM-verified: sync raw EEPROM read, dev=0 body SPI 0x62, dev=1 lens SPI 0x67)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Synchronous raw EEPROM read via CPUCOM. Clears done flag, reads data in chunks,
 *   sets done flag on success.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

int svc_eeprom_raw_read(int param_1,void *param_2,uint32_t param_3)

{
  int ok;

  eventflag_clr_flg(svc_obj_get_done_flg(param_1),1);
  ok = cpucom_svc_read_eeprom_chunk((int *)svc_obj_get_cpucom_drv(param_1),svc_obj_get_listener_cb(param_1),(uint *)param_2,(int)param_3);
  if (ok != 0) {
    twai_flg_obj(svc_obj_get_done_flg(param_1),1,(void *)0x0,_DAT_105a2af0/*ROM*/);
  }
  return ok;
}
