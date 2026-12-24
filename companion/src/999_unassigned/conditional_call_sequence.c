/* @k10d conditional_call_sequence @ 0x000f0124
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Invokes a fixed sequence of nine functions if specific bits in two global variables
 *   match a pattern.
 * summary:
 *   Checks if bit 0 of DAT_0003c066 is set, bit 1 is clear, and bit 5 of DAT_0003c395 is
 *   clear. If true, calls call_subroutine_with_0x58 through call_d5afc_with_0x57 in a
 *   specific order. The callees are unnamed, so the specific side effects are unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void conditional_call_sequence(void)

{
  if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
    cc_call_subroutine_with_0x58();
    cc_call_subroutine_with_arg_0x4e();
    cc_call_d5afc_with_0x52();
    cc_call_d5afc_with_0x55();
    cc_toggle_bit_and_dispatch_c();
    cc_toggle_bit_and_dispatch_a();
    cc_call_subroutine_with_arg_0x42();
    cc_call_subroutine_with_arg_0x56();
    cc_call_d5afc_with_0x57();
  }
  return;
}
