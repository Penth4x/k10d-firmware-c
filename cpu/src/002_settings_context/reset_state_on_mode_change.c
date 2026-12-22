/* @k10d reset_state_on_mode_change @ 0x103638e2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 002_settings_context (unit names are model-proposed)
 * purpose:
 *   Resets object state and invokes virtual methods on four global objects when a stored
 *   mode value changes.
 * summary:
 *   The function compares a value at offset 0x18 in the object against a result from
 *   read_array_element_bounded. If they differ and offset 0x204 is not 5, it calls helpers
 *   on a sub-object at offset 0x1c, then iterates three times calling virtual slot 2 on
 *   four distinct global objects. Finally, it calls virtual slot 3 on a sub-object at
 *   offset 0x224, calls empty_virtual_slot_10363f36, and clears the field at offset 0x70.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_calc_driver.h"
#include "cluster_map2.h"

void reset_state_on_mode_change(cls_105575b0 *obj)

{
  uint32_t singleton_id;
  int mode_elem;
  byte sub_byte;
  ushort table_val;
  ushort ptr_array_val;
  int stored_mode;
  uint32_t *sub_obj;
  int loop_count;

  stored_mode = obj->field_0x18;
  singleton_id = get_or_create_singleton_object_1036c796();
  mode_elem = read_array_element_bounded((uint32_t *)singleton_id, 3);
  if ((stored_mode != mode_elem) && (obj->field_0x204 != 5)) {
    sub_obj = &obj->field_0x1c;
    sub_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
    table_val = read_table_entry_at_offset((int)sub_obj, (uint)sub_byte);
    ptr_array_val = read_second_word_from_pointer_array((int)sub_obj, (uint)sub_byte);
    dispatch_three_params_and_return_offset(obj, (uint)table_val, (uint)ptr_array_val);
    dispatch_event_with_buffer_lock(obj, 1, sub_obj);
    loop_count = 3;
    mode_elem = 0;
    do {
      (((vtbl_entry *)(*(int *)(mode_elem + -0x7ffea0d4)))[2].fn)
        (((vtbl_entry *)(*(int *)(mode_elem + -0x7ffea0d4)))[2].adj + mode_elem + -0x7ffea0e8);
      (((vtbl_entry *)(*(int *)(mode_elem + -0x7ffe9ec0)))[2].fn)
        (((vtbl_entry *)(*(int *)(mode_elem + -0x7ffe9ec0)))[2].adj + mode_elem + -0x7ffe9ed4);
      (((vtbl_entry *)(*(int *)(mode_elem + -0x7ffe9cac)))[2].fn)
        (((vtbl_entry *)(*(int *)(mode_elem + -0x7ffe9cac)))[2].adj + mode_elem + -0x7ffe9cc0);
      (((vtbl_entry *)(*(int *)(mode_elem + -0x7ffe9a98)))[2].fn)
        (((vtbl_entry *)(*(int *)(mode_elem + -0x7ffe9a98)))[2].adj + mode_elem + -0x7ffe9aac);
      mode_elem = mode_elem + 0x850;
      loop_count = loop_count + -1;
    } while (-1 < loop_count);
  }
  cluster_map2_release((ClusterMap2 *)(uintptr_t)((cls_105aae94 *)&obj->field_0x224));
  empty_virtual_slot_10363f36((uint32_t)(obj));
  obj->field_0x70 = 0;
  return;
}
