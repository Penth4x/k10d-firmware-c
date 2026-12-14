/* @k10d build_control_word_and_wait @ 0x000da638
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Decodes a 16-bit lookup-table entry into a control word, performs busy-wait loops, and
 *   calls helper functions on two stack buffers.
 * summary:
 *   The function selects a 16-bit value from one of three lookup tables (DAT_000fc1b4,
 *   DAT_000fc1ac, DAT_000fc1bc) based on the value of DAT_0003c492 and an index derived
 *   from DAT_0003c190. It decodes bits of this value into a control word stored at [puVar4
 *   - 4], sets DAT_00000050 to 0xff and DAT_00000056 to 3, and performs busy-wait loops
 *   dependent on the decoded value. It then calls write_32_shorts_via_mmio on the stack
 *   buffers and compute_16_sample_histograms with the buffers and a flag, finally calling
 *   poll_and_average_status_bytes.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void build_control_word_and_wait(void)

{
  ushort uVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined1 *puVar6;
  undefined4 *puVar7;
  undefined4 uVar8;
  /* stock frame offsets 0x214..0x14: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    undefined1 auStack_214[256];
    undefined1 auStack_114[256];
  } frame_;
  puVar6 = frame_.auStack_214;
  uVar5 = 0;
  iVar3 = (int)(uint)IO8(0x3c190) >> 6;
  if ((IO8(0x3c492) == '\r') || (IO8(0x3c492) == '\x16')) {
    uVar4 = (uint)*(ushort *)(((uint8_t *)&DAT_000fc1bc) + iVar3 * 2);
  }
  else if (((IO8(0x3c492) == '\v') || (IO8(0x3c492) == '\f')) || (IO8(0x3c492) == '\x0f')) {
    uVar4 = (uint)*(ushort *)(((uint8_t *)&DAT_000fc1ac) + iVar3 * 2);
  }
  else {
    uVar4 = (uint)*(ushort *)(((uint8_t *)&DAT_000fc1b4) + iVar3 * 2);
  }
  uVar4 = uVar4 / 2;
  FUN_000dab0e();
  puVar7 = (undefined4 *)(puVar6 + -4);
  uVar8 = companion_read_ps();
  *(undefined4 *)(puVar6 + -4) = uVar8;
  __DI();
  IO16(0x50) = 0xffff;
  IO16(0x56) = 0x803;
  uVar1 = IO16(0x52);
  if (0xff05 - uVar4 < (uint)uVar1) {
    do {
      uVar1 = IO16(0x52);
    } while (0xff05 - uVar4 < (uint)uVar1);
  }
  write_32_shorts_via_mmio((int)frame_.auStack_214);
  if (((IO8(0x3c492) == '\r') || (IO8(0x3c492) == '\v')) ||
     ((IO8(0x3c492) == '\f' || ((IO8(0x3c492) == '\x0f' || (IO8(0x3c492) == '\x16')))))) {
    uVar1 = IO16(0x52);
    if (0xfc49 - uVar4 < (uint)uVar1) {
      do {
        uVar1 = IO16(0x52);
      } while (0xfc49 - uVar4 < (uint)uVar1);
    }
    write_32_shorts_via_mmio((int)frame_.auStack_114);
    uVar5 = 1;
  }
  bVar2 = IO8(0x57);
  IO8(0x57) = bVar2 & 0xfd;
  companion_write_ps(*puVar7);
  compute_16_sample_histograms((int)frame_.auStack_214,(int)frame_.auStack_114,uVar5);
  poll_and_average_status_bytes();
  return;
}
