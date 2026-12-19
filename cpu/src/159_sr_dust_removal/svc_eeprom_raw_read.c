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
#include "cpucom_svc_channel.h"
#include "eeprom_io.h"

int svc_eeprom_raw_read(int raw_self,void *arg2,uint32_t arg3)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  int ok;

  eventflag_clr_flg(self->done_flg,1);
  ok = cpucom_svc_read_eeprom_chunk((CpucomSvcChannel *)self->cpucom_drv,self->listener_cb,(uint *)arg2,(int)arg3);
  if (ok != 0) {
    twai_flg_obj(self->done_flg,1,(void *)0x0,_DAT_105a2af0/*ROM*/);
  }
  return ok;
}
