/* @k10d svc_eeprom_raw_write @ 0x1046f510
 * name: verified (ROM-verified: sync raw EEPROM write, dev=0 body SPI 0x63, dev=1 lens SPI 0x68)
 * unit: 159_sr_dust_removal (Service-Menu CPUCOM Memory/EEPROM Transport & Release Aging)
 * purpose:
 *   Synchronous raw EEPROM write via CPUCOM. Clears done flag, writes data in chunks,
 *   sets done flag on success.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

int svc_eeprom_raw_write(int param_1,void *param_2,uint32_t param_3)

{
  int ok;

  eventflag_clr_flg(svc_obj_get_done_flg(param_1),1);
  ok = send_sensor_data_via_cpucom((int *)svc_obj_get_cpucom_drv(param_1),svc_obj_get_listener_cb(param_1),(uint *)param_2,(int)param_3);
  if (ok != 0) {
    twai_flg_obj(svc_obj_get_done_flg(param_1),1,(void *)0x0,_DAT_105a2af0/*ROM*/);
  }
  return ok;
}
