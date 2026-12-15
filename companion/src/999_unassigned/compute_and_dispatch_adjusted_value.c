/* @k10d compute_and_dispatch_adjusted_value @ 0x000ccc9c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Calculates a 16-bit value from global state flags and passes it to a downstream
 *   handler.
 * summary:
 *   The function evaluates multiple global flags to determine if a value should be
 *   computed. If conditions are met, it derives a value from DAT_0003f2c6 and DAT_0003c107,
 *   optionally adjusts it via scale_by_fixed_point, and calls
 *   process_state_transition_000ccbc6 with the result. It also handles a specific
 *   initialization path involving update_state_counters and FUN_000cc5a8 when certain bit
 *   flags are set.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void compute_and_dispatch_adjusted_value(void)

{
  byte bVar1;
  int iVar2;
  
  if (((((IO8(0x3f2c6) == 0) || ((BITS8(0x3ce08).b0 != 0))) || ((BITS8(0x3ce01).b3 == 0))) ||
      (IO16(0x3cef4) != 0)) || (((BITS8(0x3c114).b3 == 0) && (-1 < (signed char)IO8(0x3f2c6))))) {
    if (((BITS8(0x3c114).b3 == 0)) && (-1 < (signed char)IO8(0x3f2c6))) {
      IO16(0x3cef4) = 0;
    }
  }
  else {
    if (((BITS8(0x3c128).b6 == 0)) && ((BITS8(0x3ce01).b0 != 0))) {
      if ((BITS8(0x3ce05).b0 == 0)) {
        if ((BITS8(0x3ce03).b2 == 0)) {
          IO16(0x3cc6a) = (ushort)IO8(0x3ce20);
          IO16(0x5e) = 0xc92;
          IO16(0x58) = (ushort)IO8(0x3ce20);
          bVar1 = IO8(0xd2);
          IO8(0xd2) = bVar1 | 0xc;
          bVar1 = IO8(0x5f);
          IO8(0x5f) = bVar1 | 1;
          IO16(0x58) = 0xffff;
          iVar2 = update_state_counters();
          if (iVar2 == 0) {
            FUN_000cc5a8();
          }
          FUN_000cc938();
        }
        if ((BITS8(0x3ce01).b0 != 0)) {
          bVar1 = IO8(0x5f);
          while (((bVar1 & 4) == 0 && ((BITS8(0x3ce01).b0 != 0)))) {
            bVar1 = IO8(0x5f);
          }
        }
      }
      clear_bit1_of_dat_0003ce01();
    }
    IO16(0x3ce2c) = IO8(0x3f2c6) & 0x3f;
    IO16(0x3cef4) = IO16(0x3ce2c);
    if ((IO8(0x3f2c6) & 0x40) == 0) {
      IO16(0x3cef4) =
           (short)((int)((IO8(0x3c107) & 0xf) << 2) >> (IO8(0x3f2c7) & 0x1f)) +
           (ushort)(IO8(0x3c107) >> 6) * -4;
      if ((short)IO16(0x3cef4) < 0) {
        IO16(0x3cef4) = 0;
      }
      IO16(0x3ce2c) = IO16(0x3ce2c) + IO16(0x3cef4);
    }
    if (IO16(0x3f2c8) != 0) {
      IO16(0x3ce2c) = scale_by_fixed_point(IO16(0x3ce2c));
    }
    process_state_transition_000ccbc6(IO16(0x3ce2c));
  }
  return;
}
