/* @k10d update_scroll_position_state @ 0x000d2058
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Calculates and updates scroll offset and limit values based on current index and size
 *   parameters.
 * summary:
 *   The function reads values from update_mode_indexed_state and
 *   compute_signed_fixed_point_value, performs arithmetic to determine a new offset (stored
 *   in DAT_0003cd57) and a limit (stored in DAT_0003cd5c). It uses a lookup table at
 *   DAT_000fb304 indexed by DAT_0003c102 to adjust the calculation. If the state changes
 *   significantly, it calls clamp_and_scale_value_000d21a6 to update related pointers and
 *   potentially calls unsigned_divide. The logic resembles a scroll or pagination update
 *   mechanism.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_scroll_position_state(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  
  iVar2 = update_mode_indexed_state();
  iVar2 = iVar2 >> 1;
  iVar6 = (IO8(0x3c102) >> 2 & 0xfe) - 0x14;
  uVar1 = (uint)IO16(0x3cd5a);
  uVar3 = compute_signed_fixed_point_value();
  IO16(0x3cd5a) = (ushort)(uVar3 >> 3);
  uVar5 = (uint)(byte)((uint8_t *)&DAT_000fb304)[IO8(0x3c102) & 7] * 4;
  IO8(0x3cd59) = (signed char)iVar2 + (signed char)uVar5;
  uVar4 = IO8(0x3cd59) - iVar6;
  if ((byte)((uint8_t *)&DAT_000fb304)[IO8(0x3c102) & 7] == 7) {
    uVar5 = uVar4 + 0x1c >> 1;
    if ((int)IO8(0x3cd5c) < (int)uVar5) {
      uVar5 = 0x1c;
      iVar2 = (uVar4 - 0x1c) + iVar6;
    }
    else {
      iVar2 = (uVar4 - uVar5) + iVar6;
      uVar4 = uVar5;
    }
  }
  IO8(0x3cd5d) = (signed char)uVar5 - IO8(0x3cd5c);
  if (((uVar1 != (uVar3 >> 3 & 0xffff)) || (iVar6 != IO8(0x3cd58))) ||
     (((BITS8(0x3ce01).b0 == 0) &&
      ((('\x02' < IO8(0x3cd5d) || ((signed char)(signed char)IO8(0x3cd5d) < -2)) || (uVar5 == uVar4)))))) {
    IO16(0x3cd50) = clamp_and_scale_value_000d21a6(iVar2);
    if (IO8(0x3cd5c) == '\x7f') {
      IO16(0x3ce5c) =
           unsigned_divide((uint)IO16(0x3cd50) * (uint)IO16(0x3ce0e),0x100 >> (IO8(0x3cd56) & 0x1f));
    }
    IO8(0x3cd5c) = (signed char)uVar5;
    IO16(0x3cd54) = clamp_and_scale_value_000d21a6((int)IO8(0x3cd59));
    IO16(0x3ce5a) = 0xf000;
    IO16(0x3ce58) = 0xf000;
  }
  IO8(0x3cd57) = (signed char)iVar2;
  IO8(0x3cd58) = (signed char)iVar6;
  return;
}
