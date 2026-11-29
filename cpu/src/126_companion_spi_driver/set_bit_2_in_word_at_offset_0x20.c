/* @k10d set_bit_2_in_word_at_offset_0x20 @ 0x1044060c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void set_bit_2_in_word_at_offset_0x20(void *obj)

{
  ushort *word_ptr = *(ushort **)((int)obj + 0x20);
  *word_ptr = *word_ptr | 4;
  return;
}
