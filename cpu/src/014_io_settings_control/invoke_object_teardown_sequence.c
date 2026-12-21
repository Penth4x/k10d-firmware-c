/* @k10d invoke_object_teardown_sequence @ 0x10369a2c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 014_io_settings_control (unit names are model-proposed)
 * purpose:
 *   Calls four helpers on an object, including a virtual method at vtable offset 0x44.
 * summary:
 *   The function takes an object pointer and performs a sequence of operations: it calls
 *   playback_viewport_pan_up on a sub-structure at offset 0xf, calls
 *   init_object_state_from_ram_flags on the object itself, invokes a virtual method (slot
 *   8) via the vtable at offset 0x44 with a this-adjustment, and finally calls
 *   ui_screen_request_sync_code4 on a sub-structure at offset 5. The pattern suggests a cleanup
 *   or deactivation routine for a complex object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_viewport.h"
#include "ui_screen_base.h"

void invoke_object_teardown_sequence(int *obj)

{
  playback_viewport_pan_up((PlaybackViewport *)(uintptr_t)(obj + 0xf));
  init_object_state_from_ram_flags((cls_105b9458 *)obj);
  (((vtbl_entry *)(*obj))[8].fn)((int)((vtbl_entry *)(*obj))[8].adj + (int)obj);
  ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)(obj + 5));
  return;
}
