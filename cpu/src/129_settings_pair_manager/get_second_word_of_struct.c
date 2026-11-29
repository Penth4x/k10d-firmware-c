/* @k10d get_second_word_of_struct @ 0x1045bd56
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t get_second_word_of_struct(uint32_t *struct_ptr)

{
  /* second 32-bit word of the struct (base + 4) */
  return struct_ptr[1];
}
