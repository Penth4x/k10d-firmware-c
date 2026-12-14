/* @k10d read_five_words_with_status_waits @ 0x000d0afa
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Reads five 16-bit values into param_1, waiting on DAT_00000070 status bits between
 *   reads.
 * summary:
 *   The function stores the low byte of DAT_0003cf08 into DAT_00000071, then calls
 *   wait_flag_and_return_masked_value to fill param_1[0]. It busy-waits until bit 3 of
 *   DAT_00000070 is set, updates DAT_00000071 with the high byte of DAT_0003cf08, and reads
 *   param_1[1] and param_1[2]. It waits for bit 4 of DAT_00000070, reads param_1[3]
 *   (passing DAT_00000071 as an argument to wait_flag_and_return_masked_value) and
 *   param_1[4], waits for bit 4 again, and finally calls read_fifo_count_and_fill_buffer(4,
 *   param_1+5). The role of DAT_00000070, DAT_00000071, and DAT_0003cf08 is not
 *   determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t read_five_words_with_status_waits(uint16_t *param_1)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  uint uVar4;
  undefined4 uVar5;
  
  uVar3 = IO16(0x3cf08);
  IO8(0x71) = (signed char)IO16(0x3cf08);
  uVar4 = wait_flag_and_return_masked_value();
  *param_1 = (short)uVar4;
  bVar1 = IO8(0x70);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x70);
  }
  IO8(0x71) = (signed char)((ushort)uVar3 >> 8);
  uVar4 = wait_flag_and_return_masked_value();
  param_1[1] = (short)uVar4;
  uVar4 = wait_flag_and_return_masked_value();
  param_1[2] = (short)uVar4;
  bVar1 = IO8(0x70);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0x70);
  }
  uVar2 = IO8(0x71);
  uVar4 = wait_flag_and_return_masked_value();
  param_1[3] = (short)uVar4;
  uVar4 = wait_flag_and_return_masked_value();
  param_1[4] = (short)uVar4;
  bVar1 = IO8(0x70);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0x70);
  }
  uVar2 = IO8(0x71);
  uVar5 = (undefined4)((undefined4)read_fifo_count_and_fill_buffer(4,param_1 + 5));
  return uVar5;
}
