/* @k10d accumulate_and_threshold_five_values @ 0x000df8de
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Accumulates five values over five iterations, applies a threshold check to each, and
 *   sets/clears corresponding bits in two global flags.
 * summary:
 *   The function loops five times, calling compute_position_deltas and adding five distinct
 *   DAT_0003c8xx globals to local accumulators. It then passes each accumulator to
 *   divide_two_integers with a constant 5. If any result exceeds 0x1c2, specific bits are
 *   set in DAT_00000004 and DAT_00000001. After calling busy_wait_on_mode_flag(0x1ea), the
 *   same bits are cleared if the threshold condition still holds, followed by a final call
 *   to busy_wait_on_mode_flag(0x154).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void accumulate_and_threshold_five_values(void)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  byte bVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  short sStack_1c;
  short sStack_1a;
  
  sStack_1a = 0;
  sStack_1c = 0;
  iVar9 = 0;
  iVar8 = 0;
  iVar7 = 0;
  bVar6 = 0;
  do {
    compute_position_deltas();
    sStack_1a = sStack_1a + IO16(0x3c814);
    sStack_1c = sStack_1c + IO16(0x3c816);
    iVar9 = (int)(short)((short)iVar9 + IO16(0x3c818));
    iVar8 = (int)(short)((short)iVar8 + IO16(0x3c810));
    iVar7 = (int)(short)((short)iVar7 + IO16(0x3c812));
    bVar6 = bVar6 + 1;
  } while (bVar6 < 5);
  sVar1 = divide_two_integers((int)sStack_1a,5);
  sVar2 = divide_two_integers((int)sStack_1c,5);
  sVar3 = divide_two_integers(iVar9,5);
  sVar4 = divide_two_integers(iVar8,5);
  sVar5 = divide_two_integers(iVar7,5);
  if (0x1c2 < sVar1) {
    bVar6 = IO8(0x4);
    IO8(0x4) = bVar6 | 0x10;
  }
  if (0x1c2 < sVar2) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 | 1;
  }
  if (0x1c2 < sVar3) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 | 2;
  }
  if (0x1c2 < sVar4) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 | 8;
  }
  if (0x1c2 < sVar5) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 | 0x10;
  }
  busy_wait_on_mode_flag(0x1ea);
  if (0x1c2 < sVar1) {
    bVar6 = IO8(0x4);
    IO8(0x4) = bVar6 & 0xef;
  }
  if (0x1c2 < sVar2) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 & 0xfe;
  }
  if (0x1c2 < sVar3) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 & 0xfd;
  }
  if (0x1c2 < sVar4) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 & 0xf7;
  }
  if (0x1c2 < sVar5) {
    bVar6 = IO8(0x1);
    IO8(0x1) = bVar6 & 0xef;
  }
  busy_wait_on_mode_flag(0x154);
  return;
}
