/* @k10d invoke_virtual_slot_six_10369aa0 @ 0x10369aa0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 014_io_settings_control (unit names are model-proposed)
 * purpose:
 *   Calls helper functions on an object and then invokes virtual slot 6 via its vtable.
 * summary:
 *   The function takes an object pointer in param_1. It calls
 *   playback_viewport_pan_left on a sub-structure at offset 0xf, calls
 *   init_object_state_from_ram_flags on the object itself, and ui_screen_request_sync_code4 on a
 *   sub-structure at offset 5. It then performs a virtual call to slot 6 (offset 0x44 in
 *   the vtable) with the object as the this-pointer, applying the this-adjustment from the
 *   vtable entry at offset 0x40. The specific roles of the callees are unknown, but the
 *   pattern is a standard object method invocation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_viewport.h"
#include "ui_screen_base.h"

void invoke_virtual_slot_six_10369aa0(cls_10557b38 *obj)

{
  playback_viewport_pan_left((PlaybackViewport *)(uintptr_t)(&obj->field_0x3c));
  init_object_state_from_ram_flags((cls_105b9458 *)obj);
  ((vtbl_entry *)(obj->field_0x0))[8].fn((int)((vtbl_entry *)(obj->field_0x0))[8].adj + (int)obj);
  ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)&obj->field_0x14);
  return;
}
