/* @k10d cls_105579a8_new @ 0x10367aba
 * name: verified (structural evidence: heap_alloc(0xac) when NULL; stores vtable 0x105579a8; returns param_1)
 * unit: 009_mode_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105579a8 (vtable 0x105579a8, 0xac bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xac) when NULL; stores vtable 0x105579a8; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_viewport.h"

cls_10557c88 * cls_105579a8_new(cls_105579a8 *obj)

{
  if ((obj != (cls_105579a8 *)0x0) ||
     (obj = (cls_105579a8 *)heap_alloc((void *)0xac), (cls_10557c88 *)obj != (cls_10557c88 *)0x0)) {
    cls_10557c88 *base = (cls_10557c88 *)obj;
    cls_10557c88_new(base);
    base->field_0x0 = (uintptr_t)(&DAT_105579a8/*ROM*/);
    *(uint32_t*)&base->field8_0x14 = 0; /* B-12s: st word store, zeroes 0x14-0x17 */
    cls_10558da4_new((cls_10558da4 *)&base->field_0x18);
    playback_viewport_new((PlaybackViewport *)(uintptr_t)(&base->field_0x40));
    base->field_0x9c = 0;
    *(uint16_t*)&base->field_0xa0 = 0; /* B-12s: sth halfword store, zeroes 0xa0-0xa1 */
    base->field_0xa2 = 0;
    base->field_0xa3 = 1;
    base->field_0xa4 = 0;
    base->field_0xa5 = 0;
    base->field_0xa6 = 0;
    base->field_0xa8 = 0x2e;
  }
  return (cls_10557c88 *)obj;
}
