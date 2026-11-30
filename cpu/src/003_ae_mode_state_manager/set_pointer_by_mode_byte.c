/* @k10d set_pointer_by_mode_byte @ 0x103640a6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * purpose:
 *   Selects a struct offset based on a mode byte and stores the resulting pointer, then
 *   calls a helper with the mode value.
 * summary:
 *   Reads the byte at offset 0x6c of the object pointed to by param_1. Depending on whether
 *   it is 0, 1, 2, or other, it sets the pointer at offset 0x70 to param_1+0xd8,
 *   param_1+0x74, or param_1+0x144 respectively. It then calls write_two_bytes_at_offset
 *   with param_1+0x1c and the corresponding integer value (3, 2, or 4). The specific camera
 *   subsystem is not identifiable from the code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void set_pointer_by_mode_byte(cls_105575b0 *obj)

{
  uint8_t mode_byte;
  uint32_t mode_val;

  mode_byte = *(uint8_t *)((char *)obj + 0x6c);
  if (mode_byte == 0) {
    obj->field_0x70 = (uint32_t)&obj->field_0xd8;
    mode_val = 3;
  }
  else if (mode_byte == 1) {
    obj->field_0x70 = (uint32_t)&obj->field_0x74;
    mode_val = 2;
  }
  else if (mode_byte == 2) {
    obj->field_0x70 = (uint32_t)&obj->field_0x144;
    mode_val = 4;
  }
  else {
    obj->field_0x70 = (uint32_t)&obj->field_0xd8;
    mode_val = 3;
  }
  write_two_bytes_at_offset((int)&obj->field_0x1c, mode_val, mode_val);
  return;
}
