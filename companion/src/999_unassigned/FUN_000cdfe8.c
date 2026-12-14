/* @k10d FUN_000cdfe8 @ 0x000cdfe8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000cdfe8(void)

{
  int iVar1;
  
  iVar1 = evaluate_state_flag_condition();
  if (-1 < iVar1) {
    if ((IO8(0x3ce00) & 0x40) == 0) {
      iVar1 = read_bits_4_to_6_of_dat_0003c037();
      if (iVar1 == 0) {
        IO8(0x3ce06) = IO8(0x3ce06) & 0x7f;
      }
    }
    else {
      iVar1 = compute_and_dispatch_flag();
      if (iVar1 == 0) {
        iVar1 = read_bits_4_to_6_of_dat_0003c037();
        if (iVar1 != 0) {
          FUN_000cdaa4();
          set_flag_bits_in_dat_0003ce00();
          if ((IO8(0x3ce02) & 0x80) == 0) {
            IO8(0x3ce08) = IO8(0x3ce08) & 0xef;
          }
          else {
            IO8(0x3ce08) = IO8(0x3ce08) | 0x10;
          }
          IO8(0x3cbef) = IO8(0x3cbef) & 0xf0 | IO8(0x3ce2f) & 0xf;
        }
        update_ce06_status_flags(0);
      }
    }
  }
  return;
}
