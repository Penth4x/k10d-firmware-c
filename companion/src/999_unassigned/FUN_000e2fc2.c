/* @k10d FUN_000e2fc2 @ 0x000e2fc2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

signed char FUN_000e2fc2(int param_1)

{
  byte bVar1;
  byte bVar2;
  signed char cVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  /* stock frame offsets 0x20..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    undefined4 uStack_20;
    uint8_t pad_0_[3];
    undefined1 uStack_19;
  } frame_;
  cVar3 = '\0';
  puVar4 = &frame_.uStack_20;
  frame_.uStack_20 = companion_read_ps();
  __DI();
  puVar5 = &frame_.uStack_20;
  if (param_1 < 5) {
    frame_.uStack_19 = IO8(0x420);
    IO8(0x420) = 0;
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0xe0 | (byte)param_1;
    toggle_ram_flag_bit5();
    bVar1 = IO8(0x400);
    IO8(0x400) = bVar1 & 0xf0;
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0xbf;
    empty_stub_000e33c4();
    bVar1 = IO8(0x0);
    bVar2 = IO8(0x0);
    IO8(0x0) = bVar2 | 0x10;
    empty_stub_000e33c4();
    cVar3 = IO8(0x0);
    cVar3 = (bVar1 & 0xf) + cVar3 * '\x10';
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 0x40;
    bVar1 = IO8(0x400);
    IO8(0x400) = bVar1 | 0xf;
    *(signed char *)(param_1 + 0x3c000) = cVar3;
    IO8(0x420) = frame_.uStack_19;
    puVar5 = puVar4;
  }
  companion_write_ps(frame_.uStack_20);
  return cVar3;
}
