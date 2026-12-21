/* @k10d rescon_done_to_events @ 0x10504fd4
 * name: verified (structural evidence: d313: decompile; runtime 4 calls with the model, waking task 14)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Turn resolution-converter events into client events: 0x80000011 bit 0x8000 -> 0x300001,
 *   0x80000012 bit 0x8000 -> 0x300002.
 * summary:
 *   VERIFIED: d313: decompile; runtime 4 calls with the model, waking task 14
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "async_listener_slot.h"

/* WARNING: Struct "cls_105d4f74": ignoring multiple overlapping fields */

uint32_t rescon_done_to_events(cls_105d4f74 *param_1,int param_2,uint param_3)

{
  if (param_2 == -0x7fffffef) {
    if ((param_3 & 0x8000) != 0) {
      async_listener_slot_notify((AsyncListenerSlot *)(AsyncListenerSlot *)(void *)&param_1->field_0x20,0x300001,0);
    }
  }
  else if ((param_2 == -0x7fffffee) && ((param_3 & 0x8000) != 0)) {
    async_listener_slot_notify((AsyncListenerSlot *)(void *)&param_1->field_0x38,0x300002,0);
  }
  return 0;
}
