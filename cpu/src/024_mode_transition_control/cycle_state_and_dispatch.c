/* @k10d cycle_state_and_dispatch @ 0x1036e300
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 024_mode_transition_control (unit names are model-proposed)
 * purpose:
 *   Cycles a 4-state counter in the object and dispatches to helpers if the new state is
 *   non-zero.
 * summary:
 *   Reads the field at offset 0xac, increments it modulo 4 (wrapping 3 to 0), and writes it
 *   back. If the resulting state is not 0, it calls map_mode_state_pair, passes the result
 *   to playback_viewport_set_rotation, calls init_object_with_three_params_1036e1d6, invokes
 *   virtual slot 8, and calls ui_screen_request_sync_code4. Returns true if the state is non-
 *   zero.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_viewport.h"
#include "ui_screen_base.h"

bool cycle_state_and_dispatch(cls_10557ecc *obj)

{
  uint32_t state;
  uint32_t mapped_pair;

  state = obj->field_0x2b0;
  if (state == 0) {
    state = 1;
  }
  else if (state == 1) {
    state = 2;
  }
  else if (state == 2) {
    state = 3;
  }
  else {
    if (state != 3) goto LAB_1036e332;
    state = 0;
  }
  obj->field_0x2b0 = state;
LAB_1036e332:
  state = obj->field_0x2b0;
  if (state != 0) {
    mapped_pair = map_mode_state_pair(obj);
    playback_viewport_set_rotation((PlaybackViewport *)(uintptr_t)(&obj->field_0x40), mapped_pair);
    init_object_with_three_params_1036e1d6((cls_105b9458 *)obj);
    (((vtbl_entry *)obj->field_0x0)[8].fn)((int)((vtbl_entry *)obj->field_0x0)[8].adj + (int)obj);
    ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)&obj->field_0x18);
  }
  return state != 0;
}
