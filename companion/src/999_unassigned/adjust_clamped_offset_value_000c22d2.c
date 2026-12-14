/* @k10d adjust_clamped_offset_value_000c22d2 @ 0x000c22d2
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Computes a delta based on a mode selector, adds it to a clamped offset variable, and
 *   derives three related values.
 * summary:
 *   The function checks several status flags and a mode selector (DAT_0003c440). If
 *   conditions are met, it calls compute_and_write_scaled_value to get a value, adjusts it,
 *   and computes a delta (cVar2) based on the current mode. It then updates DAT_0003c566
 *   (clamped between DAT_0003c3ad and DAT_0003c3ae) and derives DAT_0003c568, DAT_0003c56a,
 *   and DAT_0003c56b from this new offset. Finally, it clears a bit in DAT_0003c580 and
 *   calls three other functions (clear_flag_and_conditional_call, FUN_000c145c,
 *   dispatch_state_handler_000c599c).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void adjust_clamped_offset_value_000c22d2(void)

{
  int iVar1;
  signed char cVar2;
  
  IO8(0x3c581) = IO8(0x3c581) & 0xef;
  if (((((IO8(0x3c410) & 0x40) != 0) && ((IO8(0x3c4de) & 2) == 0)) && ((IO8(0x3c582) & 4) == 0)) &&
     (IO8(0x3c440) != '\x06')) {
    iVar1 = compute_and_write_scaled_value();
    iVar1 = iVar1 + -8;
    if (0x80 < iVar1) {
      iVar1 = 0x80;
    }
    switch(IO8(0x3c440)) {
    case '\0':
    case '\x01':
      if ((int)(uint)IO8(0x3c564) < iVar1) {
        cVar2 = (signed char)iVar1 - IO8(0x3c564);
        IO8(0x3c581) = IO8(0x3c581) | 0x10;
      }
      else {
        cVar2 = '\0';
      }
      break;
    case '\x02':
    case '\x04':
    case '\t':
    case '\n':
    case '\v':
    case '\f':
    case '\r':
    case '\x0e':
    case '\x0f':
    case '\x10':
      if ((int)(uint)IO8(0x3c564) < iVar1) {
        cVar2 = (signed char)iVar1 - IO8(0x3c564);
        IO8(0x3c581) = IO8(0x3c581) | 0x10;
      }
      else {
        cVar2 = '\0';
      }
      break;
    case '\x03':
    case '\x05':
      if ((IO8(0x3c58a) & 4) == 0) {
        cVar2 = '\0';
      }
      else {
        cVar2 = (IO8(0x3c564) + IO8(0x3c565)) - (signed char)IO16(0x3c562);
        IO8(0x3c581) = IO8(0x3c581) | 0x10;
      }
      break;
    default:
      cVar2 = '\0';
    }
    if ((IO8(0x3c581) & 0x10) != 0) {
      IO8(0x3c566) = IO8(0x3c566) + cVar2;
      if (IO8(0x3c3ae) < IO8(0x3c566)) {
        IO8(0x3c566) = IO8(0x3c3ae);
      }
      if (IO8(0x3c566) < IO8(0x3c3ad)) {
        IO8(0x3c566) = IO8(0x3c3ad);
      }
      if ((IO8(0x3c4de) & 0x20) == 0) {
        IO8(0x3c568) = IO8(0x3c566) + IO8(0x3c48a);
        IO8(0x3c56a) = (IO8(0x3c566) + IO8(0x3c48a)) - IO8(0x3c48d);
        IO8(0x3c56b) = (IO8(0x3c566) + IO8(0x3c48a)) - IO8(0x3c48d);
        if ((IO8(0x3c589) & 1) != 0) {
          IO8(0x3c56a) = IO8(0x3c56a) + IO8(0x3c567);
        }
      }
      else {
        IO8(0x3c568) = IO8(0x3c566) + 0x40;
        IO8(0x3c56a) = IO8(0x3c566) + 0x40;
        IO8(0x3c56b) = IO8(0x3c566) + 0x40;
      }
      IO8(0x3c580) = IO8(0x3c580) & 0xf3;
      clear_flag_and_conditional_call();
      FUN_000c145c();
      dispatch_state_handler_000c599c();
    }
  }
  return;
}
