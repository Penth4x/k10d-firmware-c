/* @k10d FUN_000db218 @ 0x000db218
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000db218(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 0xf;
  IO8(0x62) = 0;
  update_ram_byte_bits(0xb);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf0;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x10;
  set_ram_flag_bits();
  return;
}
