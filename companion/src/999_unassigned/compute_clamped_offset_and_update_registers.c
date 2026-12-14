/* @k10d compute_clamped_offset_and_update_registers @ 0x000c2464
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Clamps a computed value between two bounds, stores it, and updates three related offset
 *   registers based on a flag.
 * summary:
 *   The function checks three global flags (DAT_0003c410, DAT_0003c4de, DAT_0003c440)
 *   before proceeding. It calculates a value from _DAT_0003c5a0, clamps it between
 *   DAT_0003c3ad and DAT_0003c3ae, and stores the result in DAT_0003c566. It then calls
 *   clear_flag_and_conditional_call and updates DAT_0003c568, DAT_0003c56a, and
 *   DAT_0003c56b using different formulas depending on bit 6 of DAT_0003c4de. Finally, it
 *   calls FUN_000c145c and dispatch_on_state_value_000c3740.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void compute_clamped_offset_and_update_registers(void)

{
  uint uVar1;
  signed char cVar2;
  
  if ((((IO8(0x3c410) & 0x40) != 0) && ((IO8(0x3c4de) & 2) == 0)) && (IO8(0x3c440) != '\x06')) {
    uVar1 = 0x8a - ((int)(uint)IO16(0x3c5a0) >> 2);
    if ((int)uVar1 < (int)(uint)IO8(0x3c3ad)) {
      uVar1 = (uint)IO8(0x3c3ad);
    }
    if ((int)(uint)IO8(0x3c3ae) < (int)uVar1) {
      uVar1 = (uint)IO8(0x3c3ae);
    }
    cVar2 = (signed char)uVar1;
    IO8(0x3c566) = cVar2;
    clear_flag_and_conditional_call();
    if ((IO8(0x3c4de) & 0x40) == 0) {
      IO8(0x3c568) = IO8(0x3c48a) + cVar2 + IO8(0x3c569);
      IO8(0x3c56a) = (IO8(0x3c48a) + cVar2 + IO8(0x3c569)) - IO8(0x3c48d);
      IO8(0x3c56b) = (IO8(0x3c48a) + cVar2 + IO8(0x3c569)) - IO8(0x3c48d);
      if ((IO8(0x3c589) & 1) != 0) {
        IO8(0x3c56a) = IO8(0x3c56a) + IO8(0x3c567);
      }
    }
    else {
      cVar2 = cVar2 + '@';
      IO8(0x3c568) = IO8(0x3c569) + cVar2;
      IO8(0x3c56a) = IO8(0x3c569) + cVar2;
      IO8(0x3c56b) = cVar2 + IO8(0x3c569);
    }
    FUN_000c145c();
    dispatch_on_state_value_000c3740();
  }
  return;
}
