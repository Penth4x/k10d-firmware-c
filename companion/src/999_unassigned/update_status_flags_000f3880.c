/* @k10d update_status_flags_000f3880 @ 0x000f3880
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates multiple DAT flag conditions to update a set of status bytes and clear
 *   specific bits in a control word.
 * summary:
 *   The function reads several single-byte and multi-byte DAT globals to determine a state.
 *   It conditionally clears bits 0x20 and 0x04 in DAT_0003c4d0 and resets associated
 *   counters like DAT_0003c455. It calls update_status_flag_bits_000f3996 in one branch
 *   before setting DAT_0003c455 to 3, 5, or 0 based on the value of DAT_0003c44a. The final
 *   value of DAT_0003c455 is copied to DAT_0003c457.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_status_flags_000f3880(void)

{
  if (((IO8(0x3c4de) & 1) == 0) || (IO8(0x3c44c) == '\0')) {
    if (((IO8(0x3c129) & 1) == 0) || (((IO8(0x3c4df) & 8) == 0 || (IO8(0x3c44c) == '\0')))) {
      if (((IO8(0x3c394) & 0xf) >> 2 == 2) && (IO8(0x3c44c) != '\0')) {
        IO8(0x3c44a) = '\0';
        IO8(0x3c4d0) = IO8(0x3c4d0) & 0xdf;
        IO8(0x3c455) = 0;
        IO8(0x3c041) = 0;
        IO8(0x3c4d6) = IO8(0x3c4d6) & 0xfb;
        IO8(0x3c447) = '\0';
      }
      else {
        IO8(0x3c44a) = IO8(0x3c44c);
        IO8(0x3c44e) = IO8(0x3c450);
        IO8(0x3c452) = IO8(0x3c453);
        update_status_flag_bits_000f3996();
        IO8(0x3c4d0) = IO8(0x3c4d0) & 0xdf;
        if (IO8(0x3c44a) == '\0') {
          IO8(0x3c455) = 0;
        }
        else {
          IO8(0x3c4d0) = IO8(0x3c4d0) | 0x20;
          if (IO8(0x3c44a) == '\x02') {
            IO8(0x3c455) = 5;
          }
          else if (IO8(0x3c44a) == '\x01') {
            IO8(0x3c455) = 3;
          }
          else {
            IO8(0x3c455) = 0;
          }
          IO8(0x3c45c) = 0;
          IO8(0x3c459) = 0;
          IO8(0x3c460) = 0;
          IO8(0x3c45d) = 0;
          IO8(0x3c4d3) = IO8(0x3c4d3) & 0xf7;
        }
      }
    }
    else {
      IO8(0x3c44a) = '\0';
      IO8(0x3c4d0) = IO8(0x3c4d0) & 0xdf;
      IO8(0x3c455) = 0;
      IO8(0x3c041) = 0;
    }
  }
  else {
    IO8(0x3c44a) = '\0';
    IO8(0x3c4d0) = IO8(0x3c4d0) & 0xdf;
    IO8(0x3c455) = 0;
    IO8(0x3c041) = 0;
    if (IO8(0x3c447) == '\x01') {
      IO8(0x3c447) = '\0';
    }
  }
  IO8(0x3c457) = IO8(0x3c455);
  return;
}
