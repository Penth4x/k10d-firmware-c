/* @k10d compute_position_deltas @ 0x000dd68c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Reads 16-bit position values, applies scaling and sign corrections, and stores the
 *   resulting deltas relative to reference values.
 * summary:
 *   The function polls status bits in DAT_00000079 and DAT_00000085 to synchronize with a
 *   hardware state change. It reads 16-bit values from DAT_0000008a-0x90, optionally
 *   scaling them via unsigned_divide. It then calculates differences between current values
 *   and reference values stored in DAT_0003f370-0x7c, applying sign flips based on flags in
 *   DAT_0003f363. Finally, it applies a linear transformation using coefficients in
 *   DAT_0003f374 and DAT_0003f376 to the first two deltas before returning.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Removing unreachable block (ram,0x000dd75e) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void compute_position_deltas(void)

{
  short sVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  byte bVar5;
  undefined2 uVar6;
  uint uVar7;
  byte bVar12;
  ushort uVar9;
  ushort uVar10;
  ushort uVar11;
  int iVar8;
  signed char cVar13;
  uint uVar14;
  int iVar15;
  signed char cVar16;
  uint uVar17;
  uint uVar18;
  uint uStack_28;
  short sStack_1c;
  short sStack_1a;
  
  uVar2 = IO16(0x78);
  uVar3 = IO16(0x7a);
  uVar4 = IO16(0x84);
  uVar6 = IO16(0x86);
  IO16(0x78) = 0x80;
  IO16(0x84) = 0x1180;
  IO16(0x7a) = 0x8223;
  IO16(0x86) = 0x8223;
  bVar12 = IO8(0x42c);
  IO8(0x42c) = bVar12 | 0xe1;
  bVar12 = IO8(0x85);
  IO8(0x85) = bVar12 | 2;
  bVar12 = IO8(0x9);
  IO8(0x9) = bVar12 | 4;
  bVar12 = IO8(0x9);
  IO8(0x9) = bVar12 & 0xf7;
  bVar12 = IO8(0x79);
  IO8(0x79) = bVar12 | 2;
  bVar12 = IO8(0x79);
  while ((bVar12 & 0x40) == 0) {
    bVar12 = IO8(0x79);
  }
  bVar12 = IO8(0x79);
  IO8(0x79) = bVar12 & 0xbf;
  sStack_1a = IO16(0x7c);
  bVar12 = IO8(0x9);
  IO8(0x9) = bVar12 & 0xfb;
  bVar12 = IO8(0x9);
  IO8(0x9) = bVar12 | 8;
  busy_wait_on_mode_flag(5);
  bVar12 = IO8(0x79);
  IO8(0x79) = bVar12 | 2;
  bVar12 = IO8(0x79);
  while ((bVar12 & 0x40) == 0) {
    bVar12 = IO8(0x79);
  }
  bVar12 = IO8(0x79);
  IO8(0x79) = bVar12 & 0xbf;
  sStack_1c = IO16(0x7c);
  bVar12 = IO8(0x9);
  IO8(0x9) = bVar12 & 0xf7;
  bVar12 = IO8(0x9);
  IO8(0x9) = bVar12 | 4;
  bVar12 = IO8(0x85);
  while ((bVar12 & 0x40) == 0) {
    bVar12 = IO8(0x85);
  }
  bVar12 = IO8(0x85);
  IO8(0x85) = bVar12 & 0xbf;
  uVar9 = IO16(0x8a);
  uVar17 = (uint)uVar9;
  uVar10 = IO16(0x8c);
  uStack_28 = (uint)uVar10;
  uVar11 = IO16(0x8e);
  uVar18 = (uint)uVar11;
  bVar12 = 0;
  if (((IO8(0x3f55e) & 1) != 0) && (IO8(0x3f54f) != 0)) {
    if (IO8(0x3f54f) != 0) {
      do {
        bVar5 = IO8(0x85);
        IO8(0x85) = bVar5 | 2;
        bVar5 = IO8(0x85);
        while ((bVar5 & 0x40) == 0) {
          bVar5 = IO8(0x85);
        }
        bVar5 = IO8(0x85);
        IO8(0x85) = bVar5 & 0xbf;
        uVar9 = IO16(0x8a);
        uVar10 = IO16(0x8c);
        uVar11 = IO16(0x8e);
        uVar17 = uVar17 + uVar9;
        uStack_28 = uStack_28 + uVar10;
        uVar18 = uVar18 + uVar11;
        bVar12 = bVar12 + 1;
      } while (bVar12 < IO8(0x3f54f));
    }
    uVar14 = IO8(0x3f54f) + 1;
    uVar7 = uVar14 >> 1;
    uVar9 = unsigned_divide(uVar17 + uVar7,uVar14);   /* stock: r5 = count + 1, as below */
    uVar10 = unsigned_divide(uStack_28 + uVar7,uVar14);
    uVar11 = unsigned_divide(uVar18 + uVar7,uVar14);
  }
  if (((IO8(0x3c804) & 4) != 0) && ((IO8(0x3c802) & 0x80) == 0)) {
    cVar13 = IO8(0x3f3bb);
    cVar16 = IO8(0x3f3ba);
    if ((IO8(0x3c003) & 0x10) == 0) {
      cVar13 = IO8(0x3f3b1);
      cVar16 = IO8(0x3f3b0);
    }
    iVar15 = (int)cVar16;
    iVar8 = (int)cVar13;
    if (iVar15 < 0) {
      iVar15 = iVar15 * IO16(0x3c89c) + -0x800;
      sVar1 = (short)cVar16 - (short)((int)(iVar15 + ((uint)(iVar15 >> 0xb) >> 0x14)) >> 0xc);
    }
    else {
      iVar15 = iVar15 * IO16(0x3c89c) + 0x800;
      sVar1 = (short)cVar16 - (short)((int)(iVar15 + ((uint)(iVar15 >> 0xb) >> 0x14)) >> 0xc);
    }
    sStack_1a = sStack_1a + sVar1;
    if (iVar8 < 0) {
      iVar8 = iVar8 * IO16(0x3c89c) + -0x800;
      sStack_1c = sStack_1c +
                  ((short)cVar13 - (short)((int)(iVar8 + ((uint)(iVar8 >> 0xb) >> 0x14)) >> 0xc));
    }
    else {
      iVar8 = iVar8 * IO16(0x3c89c) + 0x800;
      sStack_1c = sStack_1c +
                  ((short)cVar13 - (short)((int)(iVar8 + ((uint)(iVar8 >> 0xb) >> 0x14)) >> 0xc));
    }
  }
  if ((IO8(0x3f363) & 1) == 0) {
    IO16(0x3c810) = sStack_1a - IO16(0x3f370);
  }
  else {
    IO16(0x3c810) = IO16(0x3f370) - sStack_1a;
  }
  if ((IO8(0x3f363) & 2) == 0) {
    IO16(0x3c812) = sStack_1c - IO16(0x3f372);
  }
  else {
    IO16(0x3c812) = IO16(0x3f372) - sStack_1c;
  }
  if ((IO8(0x3f363) & 4) == 0) {
    IO16(0x3c814) = uVar9 - IO16(0x3f378);
  }
  else {
    IO16(0x3c814) = IO16(0x3f378) - uVar9;
  }
  if ((IO8(0x3f363) & 8) == 0) {
    IO16(0x3c816) = uVar11 - IO16(0x3f37a);
  }
  else {
    IO16(0x3c816) = IO16(0x3f37a) - uVar11;
  }
  if ((IO8(0x3f363) & 0x10) == 0) {
    IO16(0x3c818) = uVar10 - IO16(0x3f37c);
  }
  else {
    IO16(0x3c818) = IO16(0x3f37c) - uVar10;
  }
  IO16(0x78) = uVar2;
  IO16(0x7a) = uVar3;
  IO16(0x84) = uVar4;
  IO16(0x86) = uVar6;
  iVar8 = (int)IO16(0x3c810);
  IO16(0x3c810) =
       IO16(0x3c810) -
       (short)((int)IO16(0x3f374) * (int)IO16(0x3c812) +
               ((uint)((int)IO16(0x3f374) * (int)IO16(0x3c812) >> 7) >> 0x18) >> 8);
  IO16(0x3c812) =
       IO16(0x3c812) -
       (short)(IO16(0x3f376) * iVar8 + ((uint)(IO16(0x3f376) * iVar8 >> 7) >> 0x18) >> 8);
  return;
}
