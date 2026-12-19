/* @k10d cpucom_ctrl_get_busy_flag @ 0x104617b2
 * name: verified (ROM-verified: get busy flag +0x50)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Returns the busy flag byte at offset +0x50 of the CPUCOM channel object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint8_t cpucom_ctrl_get_busy_flag(int raw_self)

{
  CpucomSvcChannel *self = (CpucomSvcChannel *)(void *)raw_self;
  return self->busy_flag;
}
