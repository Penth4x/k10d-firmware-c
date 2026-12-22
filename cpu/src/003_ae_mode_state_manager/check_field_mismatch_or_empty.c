/* @k10d check_field_mismatch_or_empty @ 0x1036404c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * purpose:
 *   Returns 1 if a field at offset 0x1c differs from a reference value or is zero.
 * summary:
 *   Calls get_value_from_byte_field to get a reference integer. Calls
 *   read_byte_at_offset_one_1051e4f6 and read_byte_at_offset_four_1051e508 on the pointer
 *   at offset 0x1c of param_1. Returns 1 if the value from read_byte_at_offset_one_1051e4f6
 *   does not match the reference or if the value from read_byte_at_offset_four_1051e508 is
 *   zero, otherwise returns 0. The specific meaning of the fields and reference value is
 *   unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_calc_driver.h"

uint32_t check_field_mismatch_or_empty(cls_105575b0 *self)

{
  uint32_t result;
  int ref_value;
  int byte_at_one;
  char byte_at_four;

  ref_value = get_value_from_byte_field((void *)self);
  byte_at_one = read_byte_at_offset_one_1051e4f6((int)&self->field_0x1c);
  byte_at_four = read_byte_at_offset_four_1051e508((int)&self->field_0x1c);
  result = 0;
  if ((byte_at_one != ref_value) || (byte_at_four == '\0')) {
    result = 1;
  }
  return result;
}
