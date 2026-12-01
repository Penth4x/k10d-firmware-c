/* @k10d select_mode_table_and_notify @ 0x1036d1ca
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 023_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Selects a mode-specific table pointer based on a mode byte and notifies a sub-object
 *   with the chosen index.
 * summary:
 *   Reads a one-byte mode selector at offset 0x6c of the object passed in param_1.
 *   Depending on the value (0, 1, 2, or other), it sets the pointer at offset 0x70 to one
 *   of three internal offsets (0xe4, 0x74, or 0x170) and determines a corresponding index
 *   (3, 2, or 4). It then calls write_two_bytes_at_offset with a sub-object at offset 0x1c
 *   and the selected index. The specific camera subsystem (e.g., exposure mode, AF mode) is
 *   not identifiable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void select_mode_table_and_notify(cls_10557d80 *obj)

{
  uint8_t mode_byte;
  uint32_t notify_index;
  uint32_t notify_index_hi;

  mode_byte = *(uint8_t *)((int)obj + 0x6c);
  if (mode_byte == 0) {
    obj->field_0x70 = (uint32_t)((int)obj + 0xe4);
    notify_index = 3;
    notify_index_hi = 3;
  }
  else if (mode_byte == 1) {
    obj->field_0x70 = (uint32_t)((int)obj + 0x74);
    notify_index = 2;
    notify_index_hi = 2;
  }
  else if (mode_byte == 2) {
    obj->field_0x70 = (uint32_t)((int)obj + 0x170);
    notify_index = 4;
    notify_index_hi = 4;
  }
  else {
    obj->field_0x70 = (uint32_t)((int)obj + 0xe4);
    notify_index = 3;
    notify_index_hi = 3;
  }
  write_two_bytes_at_offset((int)obj + 0x1c, notify_index, notify_index_hi);
  return;
}
