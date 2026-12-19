/* @k10d screen_mgr_forward_input @ 0x1046bd4a
 * name: verified (structural evidence: decomp; emulator: only the mode controller is registered (sink +0x58))
 * unit: 149_screen_manager (unit names are model-proposed)
 * purpose:
 *   Screen manager: hands the current key/status record to each registered input sink
 *   (+0x58..+0x64) whose +0x14 says active, via its +0x1c method.
 * summary:
 *   VERIFIED: decomp; emulator: only the mode controller is registered (sink +0x58)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "screen_manager.h"

void screen_mgr_forward_input(int raw_self, uint32_t key_rec)
{
  ScreenManager *self = (ScreenManager *)(void *)raw_self;
  int slot;

  /* Slot 0: is_active WITH key_rec (extra arg), then on_event if active */
  if (self->input_sinks[0] != (int *)0x0 &&
      input_sink_is_active_with_rec(self->input_sinks[0], (uint8_t *)key_rec) != 0) {
    input_sink_on_event(self->input_sinks[0], key_rec);
  }

  /* Slots 1..3: is_active WITHOUT key_rec, then on_event if active */
  for (slot = 1; slot < 4; slot++) {
    if (self->input_sinks[slot] != (int *)0x0 &&
        input_sink_is_active(self->input_sinks[slot]) != 0) {
      input_sink_on_event(self->input_sinks[slot], key_rec);
    }
  }
}
