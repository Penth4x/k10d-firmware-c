/* @k10d sync_object_state_via_virtual_call @ 0x1036db10
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 023_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on a sub-object and conditionally updates state if the result
 *   differs from current.
 * summary:
 *   The function retrieves a pointer from offset 0x70 of the input object and calls virtual
 *   slot 0xcc/8 (slot 21) with a this-adjusted pointer and a value from offset 0x248. If
 *   the return value is non-zero, it compares it against the result of
 *   read_byte_at_offset_five_1051e50e on offset 0x1c. If they differ, it calls
 *   set_byte_at_offset_five to update the state and dispatch_event_with_buffer_lock with a
 *   constant 4. This appears to be a state synchronization or event handling routine within
 *   a class structure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_calc_driver.h"

void sync_object_state_via_virtual_call(cls_10557d80 *obj)

{
  char new_state;
  char cur_state;
  void *state_ptr;
  int sub_obj;
  int vtbl;

  sub_obj = obj->field_0x70;
  vtbl = *(int *)(sub_obj);
  new_state = ((vtbl_entry *)(vtbl))[25].fn(
      sub_obj + (int)(*(short *)(vtbl + 200)),
      obj->field_0x248);
  if (new_state != '\0') {
    state_ptr = (void *)((int)obj + 0x1c);
    cur_state = read_byte_at_offset_five_1051e50e((int)state_ptr);
    if ((char)(new_state + -1) != cur_state) {
      set_byte_at_offset_five((int)state_ptr, new_state + -1);
      dispatch_event_with_buffer_lock(obj, 4, state_ptr);
    }
  }
  return;
}
