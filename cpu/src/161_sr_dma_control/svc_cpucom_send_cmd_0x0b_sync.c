/* @k10d svc_cpucom_send_cmd_0x0b_sync @ 0x10470732
 * ServiceCtrl: clears +0x44 bit 1, sends cmd 0x0b via +0x40 & +0x04, waits +0x44 bit 1.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void svc_cpucom_send_cmd_0x0b_sync(int raw_self)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  eventflag_clr_flg(self->done_flg, 1);
  write_byte_to_virtual_object((int *)(uintptr_t)self->cpucom_transport, 0xb, 1);
  send_data_via_cpucom((int *)self->cpucom_transport, (char *)self->listener_cb);
  twai_flg_obj(self->done_flg, 1, (void *)0x0, _DAT_105a2af0/*ROM*/);
}
