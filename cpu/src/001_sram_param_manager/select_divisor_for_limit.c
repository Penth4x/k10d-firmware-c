/* @k10d select_divisor_for_limit @ 0x100f15dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void select_divisor_for_limit(int limit)

{
  uint selected_bit;
  int divisor;
  int shift;

  selected_bit = 0;
  if (25000 < limit) {
    limit = 25000;
  }
  shift = 0;
  do {
    divisor = 2 << ((byte)shift & 0xf);
    if ((int)(0xc15c / divisor + (uint)(0xc15c % divisor != 0)) <= limit) {
      selected_bit = 1 << ((byte)shift & 0xf) & 0xff;
      break;
    }
    shift = shift + 1;
  } while (shift < 8);
  set_high_byte_of_word(selected_bit);
  return;
}
