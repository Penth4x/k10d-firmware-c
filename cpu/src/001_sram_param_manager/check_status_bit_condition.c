/* @k10d check_status_bit_condition @ 0x100f1942
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t check_status_bit_condition(uint status_mask)

{
  uint status_word;
  uint32_t result;

  status_word = read_byte_at_offset_0x2f();
  if ((((status_word & 6) != 0) ||
       (status_word = read_word_at_dat_offset_100f1f66(), (status_word & 0x8000) != 0)) ||
      (result = 0, (status_word & status_mask) == 0)) {
    result = 0xffffffff;
  }
  return result;
}
