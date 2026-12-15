/* @k10d build_structured_message_buffer @ 0x000d0a08
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Constructs a multi-part data buffer by allocating segments and filling them with values
 *   from a source.
 * summary:
 *   The function selects a base size and offset based on param_1, then allocates memory
 *   segments using read_fifo_count_and_fill_buffer. It populates the buffer with values
 *   retrieved from wait_flag_and_return_masked_value and data from param_3, while
 *   manipulating flags in DAT_00000079 and DAT_00000002. It concludes by calling
 *   accumulate_four_sample_values on the buffer segments and returning the final allocated
 *   pointer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t build_structured_message_buffer(int param_1,uint param_2,uint16_t *param_3)

{
  byte bVar1;
  undefined2 *puVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  int iStack_1c;
  
  if (param_1 < 3) {
    iStack_1c = 0x1b4;
    iVar6 = 0;
  }
  else if (param_1 == 9) {
    iStack_1c = 0x10a;
    iVar6 = 0x82;
  }
  else {
    iStack_1c = 0x101;
    iVar6 = 0x79;
  }
  IO16(0x3cfa8) = 0;
  if (param_1 < 4) {
    uVar3 = param_2;
    if (param_1 == 3) {
      uVar3 = 0x792;
    }
    FUN_000cffd2(param_1,uVar3 & 0xffff);
    puVar2 = (undefined2 *)read_fifo_count_and_fill_buffer(param_2 - iStack_1c,param_3);
  }
  else {
    if ((BITS8(0x3f284).b1 == 0)) {
      bVar1 = IO8(0x79);
      IO8(0x79) = bVar1 & 0xbf;
      *param_3 = param_3[-1];
    }
    else {
      uVar3 = wait_flag_and_return_masked_value();
      *param_3 = (short)uVar3;
    }
    uVar3 = wait_flag_and_return_masked_value();
    param_3[1] = (short)uVar3;
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 & 0xf7;
    IO16(0x3cf08) = *(undefined2 *)(param_1 * 2 + 0x3cfb0);
    uVar3 = wait_flag_and_return_masked_value();
    param_3[2] = (short)uVar3;
    puVar2 = (undefined2 *)read_five_words_with_status_waits(param_3 + 3);
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 | 8;
    uVar3 = wait_flag_and_return_masked_value();
    *puVar2 = (short)uVar3;
    uVar3 = wait_flag_and_return_masked_value();
    puVar2[1] = (short)uVar3;
    uVar3 = wait_flag_and_return_masked_value();
    puVar2[2] = (short)uVar3;
    puVar2 = puVar2 + 3;
  }
  accumulate_four_sample_values(puVar2);
  puVar2 = puVar2 + 4;
  iStack_1c = iStack_1c + -4;
  if (2 < param_1) {
    iVar4 = (int)((int)read_fifo_count_and_fill_buffer(iStack_1c - iVar6,puVar2));
    accumulate_four_sample_values((ushort *)(iVar4));
    puVar2 = (undefined2 *)(iVar4 + 8);
    iStack_1c = iVar6 + -4;
  }
  uVar5 = (undefined4)((undefined4)read_fifo_count_and_fill_buffer(iStack_1c,puVar2));
  return uVar5;
}
