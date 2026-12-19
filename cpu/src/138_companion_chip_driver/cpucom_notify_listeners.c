/* @k10d cpucom_notify_listeners @ 0x10461ce4
 * name: verified (ROM-verified: notifies active listeners in listeners[ch][0..3] with event ID from 0x105a720c[ch])
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Notifies active listeners in the listeners[ch][0..3] array at offset +0x54.
 *   param_2 is the channel index (must be < 9), param_3 is the argument to pass.
 *   For each non-null listener, checks if active (slot 2) and if so, invokes
 *   listener_on_event (slot 3) with event ID from ROM table 0x105a720c[ch].
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

void cpucom_notify_listeners(int param_1,int param_2,uint32_t param_3)

{
  int *listener;
  int slot;
  
  if (param_2 < 9) {
    /* Notify all 4 listener slots for this channel */
    for (slot = 0; slot < 4; slot++) {
      listener = cpucom_get_listener(param_1, param_2, slot);
      if ((listener != (int *)0x0) && listener_is_active(listener)) {
        /* Listener active: invoke listener_on_event with event ID from 0x105a720c[ch] */
        listener_on_event(listener, *(uint32_t *)(param_2 * 4 + 0x105a720c/*ROM*/), param_3);
      }
    }
  }
  return;
}
