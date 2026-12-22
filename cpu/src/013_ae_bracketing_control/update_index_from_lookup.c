/* @k10d update_index_from_lookup @ 0x10368efa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 013_ae_bracketing_control (unit names are model-proposed)
 * purpose:
 *   Updates an index field in a struct based on a lookup result and a table entry.
 * summary:
 *   The function calls a virtual method (slot 0x6c) on the object to get an index. If the
 *   index is valid (non-zero), it compares it against a current value stored at offset
 *   0x1c. If they differ, it updates the current value, retrieves a new value from a helper
 *   function, and stores both the new value and a corresponding entry from a table (at
 *   offset 0x130) into the struct at offsets 0x16 and 0x18. The callees
 *   write_byte_at_offset_five, read_byte_at_offset_five_1051e924, and
 *   read_pointer_from_table appear to be accessors or updaters for the field at offset
 *   0x1c.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_calc_driver.h"

void update_index_from_lookup(cls_10557a18 *obj)

{
  char vtbl_result;
  byte stored_index;
  uint16_t table_value;
  uint new_index;
  int index_ptr;

  vtbl_result = FUN_1038202a((uint32_t)((int)obj + 0x6c), (int)(obj->field_0x114));
  if (vtbl_result != '\0') {
    new_index = (uint)(byte)(vtbl_result - 1);
    index_ptr = (int)obj + 0x1c;
    stored_index = read_byte_at_offset_five_1051e924(index_ptr);
    if (new_index != stored_index) {
      write_byte_at_offset_five(index_ptr, new_index);
      table_value = read_pointer_from_table(index_ptr, new_index);
      *(uint16_t *)((int)obj + 0x16) = table_value;
      *(uint16_t *)((int)obj + 0x18) = *(uint16_t *)((int)obj + 0x130 + new_index * 2);
    }
  }
  return;
}
