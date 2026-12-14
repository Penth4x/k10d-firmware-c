/* @k10d sample_eight_channel_min_max_000e2a42 @ 0x000e2a42
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Reads 8 channels repeatedly to compute min/max values and stores them in a 0x3c700
 *   array.
 * summary:
 *   The function initializes a 0x3c700 array with 0x3ff/0 values, then loops 0x30 times
 *   reading 8 channels via wait_for_bit6_and_return_word. It tracks the minimum and maximum
 *   value for each of the 8 channels in the 0x3c700 array. Finally, it calculates averages
 *   of the min/max pairs and stores them at 0x3c500. It also performs a preliminary check
 *   on channel 0 (bit 0 of DAT_0003c5a3) before the main sampling loop.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sample_eight_channel_min_max_000e2a42(short param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  ushort uVar5;
  undefined2 uVar6;
  undefined2 uStack_1e;
  
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f;
  IO16(0x7a) = 0x8223;
  IO16(0x86) = 0x8223;
  IO8(0x79) = 0;
  IO8(0x78) = 0x30;
  IO8(0x85) = 0;
  IO8(0x84) = 0;
  if (param_1 == 0) {
    IO8(0x3c5a3) = 0;
    IO8(0x3c5a4) = 0;
    uStack_1e = 0x14;
    do {
      uStack_1e = uStack_1e + -1;
      uVar4 = 8;
      do {
        uVar4 = uVar4 - 1 & 0xffff;
        wait_if_flag_is_two();
        wait_if_flag_is_two();
        uVar3 = wait_for_bit6_and_return_word();
        bVar1 = IO8(0x4);
        IO8(0x4) = bVar1 & 0x8f | (*(byte *)(uVar4 + 0xfc5d0) & 7) << 4;
        if ((uint)IO8(0x3f500) < (uVar3 & 0xffff) >> 2) {
          IO8(0x3c5a3) = (byte)(1 << (*(byte *)(uVar4 + 0xfc5d8) & 0xf)) | IO8(0x3c5a3);
        }
        if (IO8(0x3c5a3) == 0xff) {
          uStack_1e = 0;
          break;
        }
      } while (uVar4 != 0);
      FUN_000cdeb8();
    } while (uStack_1e != 0);
    bVar1 = IO8(0x4);
    IO8(0x4) = bVar1 & 0x8f;
    IO8(0x3c5a3) = IO8(0x3c5a3) ^ 0xff;
    IO8(0x3c5a4) = IO8(0x3c5a4) ^ 0xff;
    FUN_000cdeb8();
    if ((IO8(0x3c5a3) & 1) == 0) {
      busy_wait_on_mode_flag(0x19);
    }
    else if (IO8(0x3f501) != '\0') {
      bVar1 = IO8(0x6);
      IO8(0x6) = bVar1 & 0xbf;
      FUN_000d5642(1);
      bVar1 = IO8(0x6);
      IO8(0x6) = bVar1 | 0x40;
      uVar5 = 0;
      do {
        FUN_000cdeb8();
        FUN_000d5642(1);
        uVar5 = uVar5 + 1;
      } while (uVar5 < 0x5d);
      FUN_000cdeb8();
    }
  }
  else {
    IO8(0x3c5a3) = 0;
    IO8(0x3c5a4) = 0;
  }
  if (param_1 == 0) {
    FUN_000cdeb8();
  }
  uVar4 = 8;
  do {
    uVar4 = uVar4 - 1 & 0xffff;
    iVar2 = uVar4 * 2;
    *(undefined2 *)(iVar2 + 0x3c700) = 0x3ff;
    *(undefined2 *)(iVar2 + 0x3c720) = 0;
    *(undefined2 *)(iVar2 + 0x3c710) = 0x3ff;
    *(undefined2 *)(iVar2 + 0x3c730) = 0;
  } while (uVar4 != 0);
  uStack_1e = 0x30;
  do {
    uVar4 = 8;
    do {
      uVar4 = uVar4 - 1 & 0xffff;
      wait_if_flag_is_two();
      wait_if_flag_is_two();
      uVar3 = wait_for_bit6_and_return_word();
      bVar1 = IO8(0x4);
      IO8(0x4) = bVar1 & 0x8f | (*(byte *)(uVar4 + 0xfc5d0) & 7) << 4;
      iVar2 = uVar4 * 2;
      if (((uVar3 & 0xffff) < (uint)*(ushort *)(iVar2 + 0x3c700)) &&
         (*(short *)(iVar2 + 0x3c700) = (short)uVar3, uVar4 == 7)) {
        compute_offset_from_flag();
      }
      if ((uint)*(ushort *)(iVar2 + 0x3c720) < (uVar3 & 0xffff)) {
        *(short *)(iVar2 + 0x3c720) = (short)uVar3;
      }
      uVar6 = (undefined2)(uVar3 >> 0x10);
      if (uVar3 >> 0x10 < (uint)*(ushort *)(iVar2 + 0x3c710)) {
        *(undefined2 *)(iVar2 + 0x3c710) = uVar6;
      }
      if ((uint)*(ushort *)(iVar2 + 0x3c730) < uVar3 >> 0x10) {
        *(undefined2 *)(iVar2 + 0x3c730) = uVar6;
      }
    } while (uVar4 != 0);
    if ((uStack_1e & 3) == 0) {
      if (param_1 == 1) {
        IO8(0xdb) = 0x13;
        uVar5 = IO16(0xd8);
        IO32(0x3c264) = (uint)uVar5 << 2;
        set_two_byte_state_pair_000ecd94();
        initialize_state_block(IO32(0x3c264));
      }
      else {
        FUN_000cdeb8();
      }
    }
    uStack_1e = uStack_1e - 1;
  } while (uStack_1e != 0);
  uVar4 = 8;
  do {
    uVar4 = uVar4 - 1 & 0xffff;
    bVar1 = *(byte *)(uVar4 + 0xfc5d8);
    iVar2 = uVar4 * 2;
    *(short *)((uint)bVar1 * 4 + 0x3c500) =
         (short)((uint)*(ushort *)(iVar2 + 0x3c700) + (uint)*(ushort *)(iVar2 + 0x3c720) >> 1);
    *(short *)(((uint)bVar1 * 2 + 1) * 2 + 0x3c500) =
         (short)((uint)*(ushort *)(iVar2 + 0x3c730) + (uint)*(ushort *)(iVar2 + 0x3c710) >> 1);
  } while (uVar4 != 0);
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x8f;
  IO16(0x78) = 0;
  IO16(0x84) = 0;
  IO8(0x3c02b) = IO8(0x3c02b) & 0xf7;
  if (IO8(0x3f501) != '\0') {
    bVar1 = IO8(0x6);
    IO8(0x6) = bVar1 & 0xbf;
    FUN_000d5642(1);
    bVar1 = IO8(0x6);
    IO8(0x6) = bVar1 | 0x40;
  }
  return;
}
