/* @k10d cpucom_listener_alloc_slot @ 0x10461bde
 * name: verified (ROM-verified: registers listener in void *listeners[9][4] at +0x54)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Registers a listener in the first free slot of the listeners[9][4] array at offset +0x54.
 *   arg2 is the channel index (must be < 9), arg3 is the listener pointer to store.
 *   Returns 1 on success, 0 if no free slot or invalid channel.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

uint32_t cpucom_listener_alloc_slot(void *raw_self,int arg2,uint32_t arg3)

{
  CpucomSvcChannel *self = (CpucomSvcChannel *)(void *)raw_self;
  int slot;
  
  if (arg2 < 9) {
    /* Find first free listener slot for this channel */
    for (slot = 0; slot < 4; slot++) {
      if (self->listeners[arg2][slot] == (int *)0x0) {
        self->listeners[arg2][slot] = (int *)arg3;
        return 1;
      }
    }
  }
  return 0;
}
