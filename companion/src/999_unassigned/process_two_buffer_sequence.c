/* @k10d process_two_buffer_sequence @ 0x000db016
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Initializes two 256-byte buffers and processes them via helper functions based on a
 *   parameter threshold.
 * summary:
 *   The function calls set_flag_and_call_helper_000db7a8 and FUN_000db218, then invokes
 *   busy_wait_on_mode_flag with an index derived from param_1 and param_2. It sets flags in
 *   bRam00000000 and DAT_00000050/56. If param_1 < 3, it waits on DAT_00000052, processes
 *   auStack_218 and auStack_118 via write_32_shorts_via_mmio, and calls
 *   compute_16_sample_histograms; otherwise, it clears a bit in DAT_00000057 and calls
 *   FUN_000d5642. Finally, it clears bit 1 of DAT_00000057.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void process_two_buffer_sequence(int param_1,int param_2)

{
  byte bVar1;
  ushort uVar2;
  undefined1 *puVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  /* stock frame offsets 0x218..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    undefined1 auStack_218[256];
    undefined1 auStack_118[256];
  } frame_;
  puVar3 = frame_.auStack_218;
  set_flag_and_call_helper_000db7a8();
  puVar4 = (undefined4 *)(puVar3 + -4);
  uVar5 = companion_read_ps();
  *(undefined4 *)(puVar3 + -4) = uVar5;
  __DI();
  FUN_000db218();
  busy_wait_on_mode_flag(*(undefined2 *)(((uint8_t *)&DAT_000fc1ac) + param_2 * 2 + param_1 * 8));
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xbf;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 4;
  IO16(0x50) = 0xffff;
  IO16(0x56) = 0x803;
  call_d5678_with_0x14();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xfb;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  if (param_1 < 3) {
    uVar2 = IO16(0x52);
    while (0xff69 < uVar2) {
      uVar2 = IO16(0x52);
    }
    write_32_shorts_via_mmio((int)frame_.auStack_218);
    uVar2 = IO16(0x52);
    while (0xfcad < uVar2) {
      uVar2 = IO16(0x52);
    }
    write_32_shorts_via_mmio((int)frame_.auStack_118);
    compute_16_sample_histograms((int)frame_.auStack_218,(int)frame_.auStack_118,1);
    poll_and_average_status_bytes();
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 & 0xfd;
  }
  else {
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 & 0xfd;
    FUN_000d5642(5);
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0xbf;
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 4;
    call_d5678_with_0x14();
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0xfb;
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 0x40;
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 & 0xfd;
  }
  companion_write_ps(*puVar4);
  return;
}
