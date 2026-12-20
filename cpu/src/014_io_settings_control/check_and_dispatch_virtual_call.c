/* @k10d check_and_dispatch_virtual_call @ 0x10369700
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 014_io_settings_control (unit names are model-proposed)
 * purpose:
 *   Checks a condition, clears a flag, and invokes a virtual method if the condition is
 *   met.
 * summary:
 *   The function calls increment_byte_and_notify to determine a boolean state. If the state
 *   is non-zero, it clears a byte at offset 0x2c1 in the object, calls
 *   init_object_state_from_ram_flags, executes a virtual call via slot at offset 0x44, and
 *   calls ui_screen_request_sync_code4. It returns the result of the initial check.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

bool check_and_dispatch_virtual_call(cls_10557b38 *obj, uint32_t sub_id)

{
  int flag_set;

  flag_set = increment_byte_and_notify((void *)obj, sub_id);
  if (flag_set != 0) {
    *(uint8_t *)((uint8_t *)obj + 0x2c1) = 0;
    init_object_state_from_ram_flags(obj);
    ((vtbl_entry *)(obj->field_0x0))[8].fn(
        (int)((vtbl_entry *)(obj->field_0x0))[8].adj + (int)obj);
    ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)&obj->field_0x14);
  }
  return flag_set != 0;
}
