/* @k10d call_helper_and_set_flag_104b7726 @ 0x104b7726
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 220_shutter_trigger (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void call_helper_and_set_flag_104b7726(uint32_t *obj_slot_ptr, uint16_t word_a, uint16_t word_b)

{
  write_two_words_to_struct_1048ef20((void *)*obj_slot_ptr, word_a, word_b);
  ((uint8_t *)obj_slot_ptr)[9] = 1;
  return;
}
