/* @k10d update_clamped_value_and_flags @ 0x000c26f8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Computes a clamped value from two inputs, stores it and derived offsets, and clears
 *   specific bits in two flag words.
 * summary:
 *   The function checks a bit in DAT_0003c129 and a bit in DAT_0003c581. If conditions are
 *   met, it calculates a difference between DAT_0003c564 and DAT_0003c565, clamps it
 *   against limits in DAT_0003c3ad and DAT_0003c3ae, and stores the result in DAT_0003c566.
 *   It then computes three related values (DAT_0003c568, DAT_0003c56a, DAT_0003c56b) based
 *   on DAT_0003c566 and other globals, clearing bits 4 and 5 in DAT_0003c580 and
 *   DAT_0003c581 before calling FUN_000c145c and dispatch_on_state_value_000c3740.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_clamped_value_and_flags(void)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = false;
  if ((BITS8(0x3c129).b0 == 0)) {
    iVar2 = ((uint)IO8(0x3c564) + (uint)IO8(0x3c565)) - (uint)IO16(0x3c562);
    if ((uint)IO8(0x3c564) + (uint)IO8(0x3c565) != (uint)IO16(0x3c562)) {
      bVar1 = true;
      if (iVar2 < (int)-(uint)IO8(0x3c3ad)) {
        iVar2 = -(uint)IO8(0x3c3ad);
      }
    }
    if ((IO8(0x3c581) & 0x40) == 0) {
      if (bVar1) {
        IO8(0x3c566) = (signed char)iVar2 + IO8(0x3c566);
        if (IO8(0x3c3ae) < IO8(0x3c566)) {
          IO8(0x3c566) = IO8(0x3c3ae);
        }
        if (IO8(0x3c566) < IO8(0x3c3ad)) {
          IO8(0x3c566) = IO8(0x3c3ad);
        }
        if ((BITS8(0x3c4de).b5 == 0)) {
          IO8(0x3c568) = IO8(0x3c48a) + IO8(0x3c566) + IO8(0x3c569);
          IO8(0x3c56a) = (IO8(0x3c48a) + IO8(0x3c566) + IO8(0x3c569)) - IO8(0x3c48d);
          IO8(0x3c56b) = (IO8(0x3c48a) + IO8(0x3c566) + IO8(0x3c569)) - IO8(0x3c48d);
          if ((BITS8(0x3c589).b0 != 0)) {
            IO8(0x3c56a) = IO8(0x3c56a) + IO8(0x3c567);
          }
        }
        else {
          IO8(0x3c568) = IO8(0x3c566) + 0x40 + IO8(0x3c569);
          IO8(0x3c56a) = IO8(0x3c566) + 0x40 + IO8(0x3c569);
          IO8(0x3c56b) = IO8(0x3c566) + 0x40 + IO8(0x3c569);
        }
        IO8(0x3c580) = IO8(0x3c580) & 0xf3;
        IO8(0x3c581) = IO8(0x3c581) & 0xf3;
        FUN_000c145c();
        dispatch_on_state_value_000c3740();
      }
    }
    else {
      IO8(0x3c566) = IO8(0x3c57f);
      IO8(0x3c580) = IO8(0x3c580) & 0xf3;
      FUN_000c145c();
      dispatch_on_state_value_000c3740();
    }
  }
  return;
}
