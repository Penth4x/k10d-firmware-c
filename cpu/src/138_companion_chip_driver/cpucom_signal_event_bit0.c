/* @k10d cpucom_signal_event_bit0 @ 0x10461c12
 * name: verified (ROM-verified: signals eventflag +0x34 bit 0x1)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Signals event flag bit 0x1 at offset +0x34 of the CPUCOM channel object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint32_t cpucom_signal_event_bit0(int raw_self)

{
  CpucomSvcChannel *self = (CpucomSvcChannel *)(void *)raw_self;
  set_flg_obj(self->event_flg, 0x1);
  return 0;
}
