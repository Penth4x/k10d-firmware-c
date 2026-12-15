/* @k10d update_state_flags_000c6dd0 @ 0x000c6dd0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates multiple state flag bytes based on complex conditional logic and calls four
 *   helper functions.
 * summary:
 *   The function evaluates a series of bit flags in DAT_0003ce06, DAT_0003ce08, and
 *   DAT_0003c035 to determine control flow. Depending on the state, it modifies bits in
 *   DAT_0003c4d5 and DAT_0003c4de, and conditionally invokes
 *   update_state_flags_and_value_000c6ea2, update_state_flags_and_value_000c6f10,
 *   update_state_flags_and_value_000c6f7c, and update_state_flags_and_value_000c6fe6. It
 *   also sets DAT_0003c468 to 6 and updates DAT_0003ce09 under specific conditions.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_state_flags_000c6dd0(void)

{
  if ((((BITS8(0x3ce06).b5 == 0)) || ((BITS8(0x3ce06).b6 == 0))) || ((BITS8(0x3ce08).b3 != 0))) {
    if ((BITS8(0x3c035).b4 == 0)) {
      IO8(0x3c4d5) = IO8(0x3c4d5) & 0xb0;
    }
    else {
      if (IO8(0x3c464) == '\x02') {
        if ((BITS8(0x3c4dd).b0 == 0)) {
          if ((((IO8(0x3c127) & 2) == 0) && ((IO8(0x3c127) & 4) == 0)) &&
             ((((IO8(0x3c127) & 0x10) == 0 &&
               (((IO8(0x3c127) & 0x40) == 0 && ((IO8(0x3c127) & 0x80) == 0)))) ||
              ((BITS8(0x3c114).b0 != 0))))) {
            update_state_flags_and_value_000c6ea2();
            update_state_flags_and_value_000c6f10();
            update_state_flags_and_value_000c6f7c();
            update_state_flags_and_value_000c6fe6();
            if (((IO8(0x3c3b3) == '\x02') && ((BITS8(0x3c030).b3 == 0))) &&
               ((BITS8(0x3c393).b4 == 0))) {
              IO8(0x3c468) = 6;
              if ((IO8(0x3c4d5) & 0x40) == 0) {
                IO8(0x3c4de) = IO8(0x3c4de) | 0x80;
              }
              IO8(0x3c4d5) = IO8(0x3c4d5) | 0x40;
            }
            else {
              BITS8(0x3c4d5).b6 = 0;
            }
          }
        }
        else {
          update_state_flags_and_value_000c6ea2();
          update_state_flags_and_value_000c6f10();
          update_state_flags_and_value_000c6f7c();
          update_state_flags_and_value_000c6fe6();
        }
      }
      else {
        BITS8(0x3c4d5).b6 = 0;
      }
      if ((IO8(0x3ce00) & 0xe0) != 0) {
        if ((IO8(0x3c4de) & 0x80) != 0) {
          BITS8(0x3ce09).b3 = 1;
        }
        IO8(0x3c4de) = IO8(0x3c4de) & 0x7f;
      }
    }
  }
  else {
    IO8(0x3c4d5) = IO8(0x3c4d5) & 0xb0;
  }
  return;
}
