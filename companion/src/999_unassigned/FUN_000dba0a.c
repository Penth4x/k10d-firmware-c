/* @k10d FUN_000dba0a @ 0x000dba0a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000dba0a(void)

{
  byte bVar1;
  
  if ((IO8(0x3c036) & 1) == 0) {
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0xbf;
    bVar1 = IO8(0x401);
    IO8(0x401) = bVar1 | 0x40;
    bVar1 = IO8(0x6);
    IO8(0x6) = bVar1 & 0xbf;
    FUN_000d5642(500);
    poll_and_average_status_bytes();
    quantize_four_sample_deltas(0x3c500,(int)&DAT_0003c520,0x3c530);
    transform_four_byte_blocks((int)&DAT_0003c520,0x3c550);
    poll_until_flag_or_timeout();
    FUN_000d5642(3000);
    configure_seven_control_registers();
    quantize_four_sample_deltas((int)&DAT_0003c640,0x3c660,0x3c670);
    transform_four_byte_blocks(0x3c660,0x3c6a0);
    bVar1 = IO8(0x6);
    IO8(0x6) = bVar1 | 0x40;
  }
  return;
}
