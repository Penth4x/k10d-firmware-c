/* @k10d FUN_000db280 @ 0x000db280
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000db280(void)

{
  byte bVar1;
  
  configure_seven_control_registers();
  busy_wait_on_mode_flag(500);
  load_and_copy_16_word_table();
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 | 0x40;
  quantize_four_sample_deltas((int)&DAT_0003c640,0x3c660,0x3c670);
  transform_four_byte_blocks(0x3c660,0x3c6a0);
  return;
}
