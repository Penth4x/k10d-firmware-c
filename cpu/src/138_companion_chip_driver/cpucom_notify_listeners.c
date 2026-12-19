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
  int iVar3;
  
  if (param_2 < 9) {
    /* listeners[ch][0..3] at +0x54: each channel has 4 slots (16 bytes) */
    iVar3 = param_2 << 4;
    do {
      /* Check listener slot 0 */
      listener = cpucom_get_listener(param_1, iVar3 >> 2);
      if ((listener != (int *)0x0) && listener_is_active(listener)) {
        /* Listener active: invoke listener_on_event with event ID from 0x105a720c[ch] */
        listener_on_event(listener, *(uint32_t *)(param_2 * 4 + 0x105a720c/*ROM*/), param_3);
      }
      /* Check listener slot 1 */
      listener = cpucom_get_listener(param_1, (iVar3 >> 2) + 1);
      if ((listener != (int *)0x0) && listener_is_active(listener)) {
        /* Listener active: invoke listener_on_event with event ID from 0x105a720c[ch] */
        listener_on_event(listener, *(uint32_t *)(param_2 * 4 + 0x105a720c/*ROM*/), param_3);
      }
      iVar3 = iVar3 + 8;
    } while (iVar3 < (param_2 << 4) + 0x10);
  }
  return;
}
