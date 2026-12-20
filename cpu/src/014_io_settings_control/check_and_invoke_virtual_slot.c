/* @k10d check_and_invoke_virtual_slot @ 0x10369742
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 014_io_settings_control (unit names are model-proposed)
 * purpose:
 *   Checks a condition via a helper, and if true, clears a flag, calls two helpers, and
 *   invokes virtual slot 8 of the object.
 * summary:
 *   The function calls decrement_byte_and_notify to get a status. If non-zero, it clears
 *   the byte at offset 0x2c1 of the object, calls init_object_state_from_ram_flags, invokes
 *   virtual slot 8 (offset 0x44) on the object, and calls ui_screen_request_sync_code4 with a
 *   pointer to the 5th word of the object. It returns the status from the initial check.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

bool check_and_invoke_virtual_slot(cls_10557b38 *obj, uint32_t sub_id)

{
  int status;

  status = decrement_byte_and_notify((uint32_t)obj, sub_id);
  if (status != 0) {
    ((uint8_t *)&obj->field_0x2c0)[1] = 0;
    init_object_state_from_ram_flags(obj);
    ((vtbl_entry *)obj->field_0x0)[8].fn((int)((vtbl_entry *)obj->field_0x0)[8].adj + (int)obj);
    ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)&obj->field_0x14);
  }
  return status != 0;
}
