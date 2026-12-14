/* @k10d adjust_clamped_value_and_notify @ 0x000c2564
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Updates a clamped state variable based on a computed offset and calls two notification
 *   functions.
 * summary:
 *   The function checks two flag bits in DAT_0003c129 and DAT_0003c582. If clear, it calls
 *   clamp_offset_to_range to get a value, computes a signed offset relative to 0x40, and
 *   clamps it against DAT_0003c3ad. It then updates DAT_0003c566 with this offset, clamping
 *   it between DAT_0003c3ad and DAT_0003c3ae, setting bits 2 or 3 in DAT_0003c581 if limits
 *   are hit. Finally, it updates several derived values (DAT_0003c568, 0x56a, 0x56b) and
 *   calls FUN_000c145c and dispatch_state_handler_000c599c.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void adjust_clamped_value_and_notify(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  
  bVar1 = false;
  if (((IO8(0x3c129) & 1) == 0) && ((IO8(0x3c582) & 4) == 0)) {
    iVar2 = clamp_offset_to_range(IO8(0x3c47d),IO8(0x3c480));
    iVar3 = 0;
    if (iVar2 != 0x40) {
      bVar1 = true;
      iVar3 = iVar2 + -0x40;
      if (iVar2 + -0x40 < (int)-(uint)IO8(0x3c3ad)) {
        iVar3 = -(uint)IO8(0x3c3ad);
      }
    }
    if ((IO8(0x3c581) & 0x40) == 0) {
      if (bVar1) {
        IO8(0x3c566) = IO8(0x3c566) + (signed char)iVar3;
        if (IO8(0x3c3ae) < IO8(0x3c566)) {
          IO8(0x3c566) = IO8(0x3c3ae);
          IO8(0x3c581) = IO8(0x3c581) | 4;
        }
        if (IO8(0x3c566) < IO8(0x3c3ad)) {
          IO8(0x3c566) = IO8(0x3c3ad);
          IO8(0x3c581) = IO8(0x3c581) | 8;
        }
        if ((IO8(0x3c4de) & 0x20) == 0) {
          IO8(0x3c568) = IO8(0x3c48a) + IO8(0x3c566) + IO8(0x3c569);
          IO8(0x3c56a) = (IO8(0x3c48a) + IO8(0x3c566) + IO8(0x3c569)) - IO8(0x3c48d);
          IO8(0x3c56b) = (IO8(0x3c48a) + IO8(0x3c566) + IO8(0x3c569)) - IO8(0x3c48d);
          if ((IO8(0x3c589) & 1) != 0) {
            IO8(0x3c56a) = IO8(0x3c56a) + IO8(0x3c567);
          }
        }
        else {
          IO8(0x3c568) = IO8(0x3c566) + 0x40 + IO8(0x3c569);
          IO8(0x3c56a) = IO8(0x3c566) + 0x40 + IO8(0x3c569);
          IO8(0x3c56b) = IO8(0x3c566) + 0x40 + IO8(0x3c569);
        }
        IO8(0x3c580) = IO8(0x3c580) & 0xf3;
        FUN_000c145c();
        dispatch_state_handler_000c599c();
      }
    }
    else {
      IO8(0x3c566) = IO8(0x3c57f);
      IO8(0x3c580) = IO8(0x3c580) & 0xf3;
      FUN_000c145c();
      dispatch_state_handler_000c599c();
    }
  }
  return;
}
