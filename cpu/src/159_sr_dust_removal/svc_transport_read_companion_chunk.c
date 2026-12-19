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
#include "cpucom_svc_channel.h"
#include "eeprom_io.h"

int svc_transport_read_companion_chunk(int raw_self,void *arg2)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  int ok;

  eventflag_clr_flg(self->done_flg,1);
  ok = cpucom_svc_read_companion_chunk((CpucomSvcChannel *)self->cpucom_drv,self->listener_cb,(int *)arg2);
  if (ok != 0) {
    twai_flg_obj(self->done_flg,1,(void *)0x0,_DAT_105a2af0/*ROM*/);
  }
  return ok;
}
