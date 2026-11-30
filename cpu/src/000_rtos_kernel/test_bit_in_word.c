/* @k10d test_bit_in_word @ 0x10010012
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool test_bit_in_word(void)
{
  int  bit_index;   /* r0 / r4: byte offset into the halfword field */
  char word_base;   /* r13: sign-extended byte base (extsb r13)     */

  return (*(ushort *)(word_base + bit_index) & 1) != 0;
}
