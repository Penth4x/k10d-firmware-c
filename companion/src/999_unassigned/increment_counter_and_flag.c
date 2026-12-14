/* @k10d increment_counter_and_flag @ 0x000e214e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Increments a global counter, sets a bit in a status byte, and conditionally updates a
 *   flag based on a callee's return value.
 * summary:
 *   The function sets bit 3 of bRam00000000 and clears bit 1 of DAT_00000003. It calls
 *   poll_flag_and_set_state(5); if the result is 0, it sets bit 4 of DAT_00000003, calls
 *   wait_and_write_byte_000e0fec(0xff) to store a value in param_1, and calls
 *   poll_flag_and_set_status(5). Finally, it increments DAT_0003c122 by 0x40 if non-zero
 *   and returns it.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

signed char increment_counter_and_flag(uint8_t *param_1)

{
  byte bVar1;
  int iVar2;
  undefined1 uVar3;
  
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 8;
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 & 0xef;
  iVar2 = poll_flag_and_set_state(5);
  if (iVar2 == 0) {
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 | 0x10;
    uVar3 = wait_and_write_byte_000e0fec(0xff);
    *param_1 = uVar3;
    poll_flag_and_set_status(5);
  }
  if (IO8(0x3c122) != '\0') {
    IO8(0x3c122) = IO8(0x3c122) + '@';
  }
  return IO8(0x3c122);
}
