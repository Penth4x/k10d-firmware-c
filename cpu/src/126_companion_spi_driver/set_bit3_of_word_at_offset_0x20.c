/* @k10d set_bit3_of_word_at_offset_0x20 @ 0x104405ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void set_bit3_of_word_at_offset_0x20(void *ctrl, int op)
{
  ushort *reg_ptr;

  /* 16-bit register address stored at ctrl+0x20 */
  reg_ptr = *(ushort **)((int)ctrl + 0x20);
  if (op == 0x20) {
    *reg_ptr &= 0xFFF7; /* clear bit 3 */
  }
  else {
    *reg_ptr |= 0x8;    /* set bit 3 */
  }
}
