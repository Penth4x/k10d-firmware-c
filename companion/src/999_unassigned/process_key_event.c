/* @k10d process_key_event @ 0x000da51a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Handles a key input event by reading a value from a lookup table and updating state
 *   flags.
 * summary:
 *   The function checks a status flag in DAT_0003c4de. If clear, it initializes state. If
 *   set, it uses DAT_0003c493 to index into a table at 0x000fc1ac, retrieves a short value,
 *   and calls busy_wait_on_mode_flag with an offset. It then waits on a timer/counter
 *   (DAT_00000052), calls write_32_shorts_via_mmio to process data into stack buffers, and
 *   finally calls compute_16_sample_histograms with the results. The logic suggests
 *   handling a specific input or state transition based on the value in DAT_0003c493.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void process_key_event(void)

{
  short sVar1;
  byte bVar2;
  ushort uVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  /* stock frame offsets 0x21c..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    undefined4 uStack_21c;
    undefined1 auStack_218[256];
    undefined1 auStack_118[256];
  } frame_;
  puVar7 = &frame_.uStack_21c;
  puVar6 = &frame_.uStack_21c;
  frame_.uStack_21c = companion_read_ps();
  __DI();
  uVar5 = 0;
  if ((IO8(0x3c4de) & 0x10) == 0) {
    FUN_000dab1c();
    IO16(0x50) = 0xffff;
    IO16(0x56) = 0x803;
  }
  else {
    if (IO8(0x3c493) == '\b') {
      iVar4 = 0;
    }
    else if (IO8(0x3c493) == '\t') {
      iVar4 = 1;
    }
    else {
      iVar4 = 2;
    }
    sVar1 = *(short *)(((uint8_t *)&DAT_000fc1ac) + (uint)IO8(0x3c49e) * 2 + iVar4 * 8);
    FUN_000db218();
    busy_wait_on_mode_flag(sVar1 + -0xbe);
    bVar2 = IO8(0x0);
    IO8(0x0) = bVar2 & 0xbf;
    FUN_000dab1c();
    IO16(0x50) = 0xffff;
    IO16(0x56) = 0x803;
    FUN_000db218();
    puVar7 = puVar6;
  }
  uVar3 = IO16(0x52);
  while (0xff69 < uVar3) {
    uVar3 = IO16(0x52);
  }
  write_32_shorts_via_mmio((int)frame_.auStack_218);
  if ((((IO8(0x3c492) == '\x03') || (IO8(0x3c492) == '\x05')) || (IO8(0x3c493) == '\b')) ||
     (IO8(0x3c493) == '\n')) {
    uVar3 = IO16(0x52);
    while (0xfcad < uVar3) {
      uVar3 = IO16(0x52);
    }
    write_32_shorts_via_mmio((int)frame_.auStack_118);
    uVar5 = 1;
  }
  bVar2 = IO8(0x57);
  IO8(0x57) = bVar2 & 0xfd;
  companion_write_ps(frame_.uStack_21c);
  compute_16_sample_histograms((int)frame_.auStack_218,(int)frame_.auStack_118,uVar5);
  poll_and_average_status_bytes();
  return;
}
