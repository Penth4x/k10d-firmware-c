/* @k10d update_status_flags_and_counters_000cdcf4 @ 0x000cdcf4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates internal state flags and counters based on current status bits and calls helper
 *   functions.
 * summary:
 *   The function manipulates several global status bytes (DAT_0003ce07, DAT_0003ce02,
 *   DAT_0003ce04, DAT_0003ce08) using bitwise operations. It calls
 *   reset_state_and_dispatch, update_indexed_counter_state, and accumulate_signed_offsets
 *   unconditionally, and conditionally calls adjust_counter_by_flag based on specific flag
 *   combinations. It also updates counter-like values in DAT_0003cc30 and DAT_0003ce60
 *   under certain conditions.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_status_flags_and_counters_000cdcf4(void)

{
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  bool bVar4;
  signed char cVar5;
  
  sVar3 = IO16(0x3ce60);
  uVar2 = IO16(0x3ce18);
  uVar1 = IO16(0x3cc30);
  BITS8(0x3ce07).b0 = 1;
  reset_state_and_dispatch();
  IO8(0x3ce14) = (signed char)IO16(0x3ce18) - (signed char)uVar2;
  IO8(0x3ce07) = IO8(0x3ce07) & 0xfe;
  update_indexed_counter_state();
  accumulate_signed_offsets();
  cVar5 = '\x01';
  if ((BITS8(0x3cb80).b0 == 0)) {
    IO8(0x3ce07) = IO8(0x3ce07) & 0xf7;
    if ((((BITS8(0x3ce01).b5 != 0)) || ((BITS8(0x3ce62).b3 != 0))) || ((BITS8(0x3ce02).b3 != 0))) {
      cVar5 = '\x02';
    }
  }
  else {
    BITS8(0x3ce04).b3 = 0;
    if ((IO16(0x3ce60) < 0) && ((BITS8(0x3c127).b3 != 0))) {
      bVar4 = false;
      if ((IO8(0x3cc6e) != '\x11') && (IO8(0x3cc6e) != '\n')) {
        bVar4 = true;
      }
      if (((!bVar4) && ((IO8(0x3c102) & 7) == 3)) &&
         ((((BITS8(0x3ce00).b6 != 0) && ((BITS8(0x3ce02).b1 != 0))) ||
          (((BITS8(0x3ce00).b6 == 0) && ((BITS8(0x3f286).b6 != 0))))))) {
        adjust_counter_by_flag();
      }
    }
    if (((IO8(0x3ce07) & 8) != 0) && (uVar1 < IO16(0x3cc30))) {
      IO16(0x3cc30) = uVar1;
      IO16(0x3ce60) = sVar3;
    }
    if (IO16(0x3ce60) < 0) {
      cVar5 = '\x02';
    }
  }
  IO8(0x3ce02) = IO8(0x3ce02) & 0xf3 | cVar5 << 2;
  BITS8(0x3ce08).b6 = 0;
  update_state_flag_bits();
  return;
}
