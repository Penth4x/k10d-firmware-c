/* @k10d FUN_000d0cb6 @ 0x000d0cb6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d0cb6(void)

{
  zero_fill_two_byte_array(0x48,(volatile void *)&DAT_0003cf10);
  IO8(0x3ce62) = 0;
  return;
}
