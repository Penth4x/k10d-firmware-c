/* @k10d initialize_status_flags_000c8950 @ 0x000c8950
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Resets a block of byte flags and calls six helper functions to set initial state.
 * summary:
 *   The function writes specific values (0x40, 0, etc.) to a contiguous block of globals
 *   starting at DAT_0003c37f, preserving bit 5 of DAT_0003c383. It then invokes six unnamed
 *   helper functions (update_status_flags_000c9204, compute_state_from_mode_index,
 *   update_status_flag_bits_000c9268, pack_status_byte_fields,
 *   build_status_byte_from_flags, accumulate_status_flags). Finally, it conditionally
 *   updates DAT_0003c385 and DAT_0003c381 based on the state of other global flags.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_status_flags_000c8950(void)

{
  IO8(0x3c37f) = 0x40;
  IO8(0x3c380) = 0;
  IO8(0x3c381) = 0;
  IO8(0x3c382) = 0;
  IO8(0x3c383) = IO8(0x3c383) & 0x20;
  IO8(0x3c384) = 0;
  IO8(0x3c385) = 0x40;
  IO8(0x3c386) = 0x40;
  IO8(0x3c388) = 0;
  IO8(0x3c389) = 0;
  IO8(0x3c38b) = 0;
  IO8(0x3c38a) = 0;
  IO8(0x3c38c) = 0;
  IO8(0x3c38d) = 0;
  IO8(0x3c38e) = 0;
  update_status_flags_000c9204();
  compute_state_from_mode_index();
  update_status_flag_bits_000c9268();
  pack_status_byte_fields();
  if (((BITS8(0x3c4de).b1 != 0)) &&
     (((BITS8(0x3c129).b0 == 0) ||
      ((((BITS8(0x3c129).b0 != 0) && ((BITS8(0x3c1eb).b5 != 0))) && ((BITS8(0x3c038).b1 == 0)))))))
  {
    IO8(0x3c385) = IO8(0x3c574);
  }
  IO8(0x3c386) = (undefined1)((int)(uint)IO16(0x3c5a0) >> 2);
  build_status_byte_from_flags();
  accumulate_status_flags();
  if ((BITS8(0x3c58b).b0 == 0)) {
    IO8(0x3c381) = IO8(0x3c578);
  }
  else {
    IO8(0x3c381) = IO8(0x3c571);
    if (((((BITS8(0x3c589).b0 != 0)) && ((BITS8(0x3c18f).b3 == 0))) ||
        ((IO8(0x3c492) == '\x06' || ((IO8(0x3c492) == '\r' || (IO8(0x3c492) == '\x16')))))) ||
       (IO8(0x3c493) == '\n')) {
      IO8(0x3c381) = IO8(0x3c578);
    }
  }
  return;
}
