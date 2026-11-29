/* @k10d write_two_words_to_struct_1048ef2a @ 0x1048ef2a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void write_two_words_to_struct_1048ef2a(uint16_t *obj_ptr, uint16_t word_0x2a, uint16_t word_0x2c)

{
  /* halfword stores at byte offsets 0x2a and 0x2c of the object */
  obj_ptr[0x15] = word_0x2a; /* 0x15 * sizeof(uint16_t) = 0x2a */
  obj_ptr[0x16] = word_0x2c; /* 0x16 * sizeof(uint16_t) = 0x2c */
  return;
}
