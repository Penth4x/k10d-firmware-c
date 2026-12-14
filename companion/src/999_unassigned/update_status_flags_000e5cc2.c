/* @k10d update_status_flags_000e5cc2 @ 0x000e5cc2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears and conditionally sets bits in a cluster of status/control bytes based on
 *   complex logical conditions.
 * summary:
 *   The function initializes DAT_0003c034 to 0 and clears specific bits in DAT_0003c022,
 *   DAT_0003c05d, DAT_0003c067, and DAT_0003c021. It then evaluates a series of bitwise
 *   conditions on various DAT_0003cxxx globals to set specific bits in these registers,
 *   including setting DAT_0003c034 to 0x4b or 0xb. Finally, it clears bit 3 of DAT_0003c021
 *   and calls update_status_flag_bit0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_status_flags_000e5cc2(void)

{
  IO8(0x3c034) = 0;
  IO8(0x3c022) = IO8(0x3c022) & 0xfb;
  IO8(0x3c05d) = IO8(0x3c05d) & 0xfe;
  IO8(0x3c067) = IO8(0x3c067) & 0x7f;
  IO8(0x3c021) = IO8(0x3c021) & 0xfd;
  if (((IO8(0x3c030) & 4) == 0) && ((IO8(0x3c02f) & 1) == 0)) {
    if (((IO8(0x3c02b) & 2) == 0) && ((IO8(0x3c020) & 0x10) != 0)) {
      IO8(0x3c034) = 0x4b;
    }
    else {
      IO8(0x3c034) = 0xb;
    }
    if ((((((IO8(0x3c030) & 0xb) != 0xb) || ((IO8(0x3c000) & 0xb6) != 0xb6)) ||
         ((IO8(0x3c035) & 0x9f) != 0x9f)) ||
        (((IO8(0x3c035) & 0x7f) >> 5 != (IO8(0x3c039) & 0x7f) >> 5 ||
         ((int)((uint)IO8(0x3c021) << 0x1a) < 0)))) ||
       (((IO8(0x3c037) & 0x4b) != 0x4b ||
        (((IO8(0x3c036) & 0x80) != 0x80 || ((IO8(0x3c036) & 0x1e) != (IO8(0x3c03a) & 0x1e))))))) {
      IO8(0x3c022) = IO8(0x3c022) | 4;
    }
    if (IO8(0x3c081) == '\x05') {
      IO8(0x3c081) = '\0';
      IO8(0x3c022) = IO8(0x3c022) | 4;
    }
    if (((IO8(0x3c022) & 4) != 0) || ((IO8(0x3c000) & 1) == 0)) {
      IO8(0x3c05d) = IO8(0x3c05d) | 1;
    }
    if (((IO8(0x3c035) & 0x80) == 0) || ((IO8(0x3c000) & 0x20) == 0)) {
      IO8(0x3c067) = IO8(0x3c067) | 0x80;
    }
    if (((IO8(0x3f504) & 0x10) == 0) &&
       ((((((IO8(0x3c129) & 1) != 0 && ((IO8(0x3c127) & 1) == 0)) && (IO8(0x3c3b5) == '\0')) ||
         ((((IO8(0x3c4d3) & 8) != 0 && ((IO8(0x3c07f) & 1) == 0)) && ((IO8(0x3c393) & 2) != 0)))) ||
        (((((IO8(0x3c02b) & 0x20) != 0 && (((IO8(0x3c393) & 2) != 0 || ((IO8(0x3c393) & 4) != 0))))
          || ((IO8(0x3c393) & 8) != 0)) || (((IO8(0x3c4df) & 1) != 0 && ((IO8(0x3c393) & 2) != 0))))
        )))) {
      IO8(0x3c021) = IO8(0x3c021) | 2;
    }
  }
  IO8(0x3c021) = IO8(0x3c021) & 0xdf;
  update_status_flag_bit0();
  return;
}
