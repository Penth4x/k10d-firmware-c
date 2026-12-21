/* @k10d increment_byte_and_notify @ 0x10369784
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 014_io_settings_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_viewport.h"

uint32_t increment_byte_and_notify(cls_10557b38 *obj, int delta)

{
  uint32_t result;

  if (obj->_pad_0x2b0[0] == 0x11) {
    result = 0;
  }
  else {
    int clamped = (uint32_t)obj->_pad_0x2b0[0] + delta;
    if (0x11 < clamped) {
      clamped = 0x11;
    }
    obj->_pad_0x2b0[0] = (uint8_t)clamped;
    playback_viewport_set_zoom_pct(
        (PlaybackViewport *)(uintptr_t)((int)&obj->field_0x3c),
        *(uint16_t *)((uint32_t)obj->_pad_0x2b0[0] * 2 + 0x10557b14 /*ROM*/));
    result = 1;
  }
  return result;
}
