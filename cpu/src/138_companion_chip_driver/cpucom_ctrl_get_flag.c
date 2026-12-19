/* @k10d cpucom_ctrl_get_flag @ 0x10461910
 * name: verified (ROM-verified: get flag +0x51)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Returns the flag byte at offset +0x51 of the CPUCOM channel object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint8_t cpucom_ctrl_get_flag(int raw_self)

{
  CpucomSvcChannel *self = (CpucomSvcChannel *)(void *)raw_self;
  return self->flag;
}
