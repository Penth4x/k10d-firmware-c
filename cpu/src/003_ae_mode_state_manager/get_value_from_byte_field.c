/* @k10d get_value_from_byte_field @ 0x10364084
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * purpose:
 *   Returns a small integer (4, 9, or 16) based on the value of a byte at offset 0x6c in
 *   the input structure.
 * summary:
 *   The function reads a single byte from offset 0x6c of the object pointed to by param_1.
 *   It maps the byte value 0x00 to 9, 0x01 to 4, and 0x02 to 16, defaulting to 9 for any
 *   other value. No other memory locations are accessed and no external functions are
 *   called.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t get_value_from_byte_field(cls_105575b0 *self)

{
  uint8_t mode_byte;
  uint32_t result;

  mode_byte = *(uint8_t *)((char *)self + 0x6c);
  result = 9;
  if (mode_byte == 0) {
    result = 9;
  }
  else if (mode_byte == 1) {
    result = 4;
  }
  else if (mode_byte == 2) {
    result = 0x10;
  }
  return result;
}
