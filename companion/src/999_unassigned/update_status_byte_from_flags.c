/* @k10d update_status_byte_from_flags @ 0x000dd122
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Maps bits from DAT_0003c805 and DAT_0003c804 into a status byte at DAT_0003f568.
 * summary:
 *   The function reads a flag byte at DAT_0003c805 and a bit from DAT_0003c804, then sets
 *   or clears corresponding bits in DAT_0003f568. It also stores a clamped value derived
 *   from DAT_0003c80c into DAT_0003f56a and calls clamp_and_scale_byte with DAT_0003c808 to
 *   store the result in DAT_0003f56b. The specific meaning of the flags and the target
 *   status byte is not determinable from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_status_byte_from_flags(void)

{
  uint uVar1;
  
  if ((BITS8(0x3c805).b6 == 0)) {
    BITS8(0x3f568).b6 = 0;
  }
  else {
    BITS8(0x3f568).b6 = 1;
  }
  if ((BITS8(0x3c805).b5 == 0)) {
    BITS8(0x3f568).b5 = 0;
  }
  else {
    BITS8(0x3f568).b5 = 1;
  }
  if ((BITS8(0x3c805).b1 == 0)) {
    BITS8(0x3f568).b4 = 0;
  }
  else {
    BITS8(0x3f568).b4 = 1;
  }
  if ((BITS8(0x3c805).b0 == 0)) {
    BITS8(0x3f568).b3 = 0;
  }
  else {
    BITS8(0x3f568).b3 = 1;
  }
  if ((BITS8(0x3c805).b3 == 0)) {
    BITS8(0x3f568).b2 = 0;
  }
  else {
    BITS8(0x3f568).b2 = 1;
  }
  if ((BITS8(0x3c805).b2 == 0)) {
    BITS8(0x3f568).b1 = 0;
  }
  else {
    BITS8(0x3f568).b1 = 1;
  }
  if (((IO8(0x3c804) & 1 ^ 0xff) & 1) == 0) {
    BITS8(0x3f568).b0 = 0;
  }
  else {
    BITS8(0x3f568).b0 = 1;
  }
  uVar1 = (int)(uint)IO16(0x3c80c) >> 4;
  if (0xff < uVar1) {
    uVar1 = 0xff;
  }
  IO8(0x3f56a) = (undefined1)uVar1;
  IO8(0x3f56b) = clamp_and_scale_byte(IO16(0x3c808));
  return;
}
