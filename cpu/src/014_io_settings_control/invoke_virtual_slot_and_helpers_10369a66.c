/* @k10d invoke_virtual_slot_and_helpers_10369a66 @ 0x10369a66
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 014_io_settings_control (unit names are model-proposed)
 * purpose:
 *   Calls two helpers on the object, invokes virtual slot 8, then calls a fourth helper on
 *   a sub-object.
 * summary:
 *   The function takes an object pointer (param_1) and performs a sequence of operations:
 *   it calls playback_viewport_pan_down on a field at offset 0xf, calls
 *   init_object_state_from_ram_flags on the object itself, invokes virtual slot 8 (offset
 *   0x44) with a this-adjustment from offset 0x40, and finally calls ui_screen_request_sync_code4
 *   on a field at offset 5. The virtual call idiom indicates a Cfront-style object with a
 *   vtable at *param_1. The specific subsystem is not determinable from the pseudocode
 *   alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_viewport.h"
#include "ui_screen_base.h"

void invoke_virtual_slot_and_helpers_10369a66(cls_10557b38 *obj)

{
  vtbl_entry *slot;

  playback_viewport_pan_down((PlaybackViewport *)(uintptr_t)(&obj->field_0x3c));
  init_object_state_from_ram_flags((cls_105b9458 *)obj);
  slot = &((vtbl_entry *)obj->field_0x0)[8];
  slot->fn((int)slot->adj + (int)obj);
  ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)&obj->field_0x14);
  return;
}
