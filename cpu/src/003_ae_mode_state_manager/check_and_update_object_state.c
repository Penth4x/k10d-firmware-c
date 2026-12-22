/* @k10d check_and_update_object_state @ 0x10364aa2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on a sub-object to get a state, then updates a local field if
 *   it differs from the current value.
 * summary:
 *   The function dereferences a pointer at offset 0x70 of the input object. If non-null, it
 *   calls virtual slot 0x19 (offset 0xcc) on that sub-object, passing a value from offset
 *   0x20c of the main object. If the result is non-zero, it compares the result (minus 1)
 *   against the value returned by read_byte_at_offset_five_1051e50e for a field at offset
 *   0x1c. If they differ, it updates that field via set_byte_at_offset_five and calls
 *   dispatch_event_with_buffer_lock with the constant 4.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_calc_driver.h"

void check_and_update_object_state(cls_105575b0 *obj)

{
  uint32_t sub_obj;
  char new_state;
  char cur_state;
  void *state_field;

  sub_obj = obj->field_0x70;
  if (sub_obj != 0) {
    new_state = ((vtbl_entry *)(*(uint32_t *)sub_obj))[25].fn(
        (int)(short)(*(uint16_t *)(*(uint32_t *)sub_obj + 0xc8)) + (int)sub_obj,
        obj->field_0x20c);
    if (new_state != '\0') {
      state_field = (void *)&obj->field_0x1c;
      cur_state = read_byte_at_offset_five_1051e50e((int)state_field);
      if ((char)(new_state + -1) != cur_state) {
        set_byte_at_offset_five((int)state_field, new_state + -1);
        dispatch_event_with_buffer_lock(obj, 4, state_field);
      }
    }
  }
  return;
}
