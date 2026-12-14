/* @k10d clear_flag_if_conditions_met @ 0x000c716c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Clears specific bits in DAT_0003c4d1 based on a complex set of conditions involving
 *   multiple DAT globals.
 * summary:
 *   The function evaluates a large boolean expression involving several DAT_0003cxxx
 *   globals. If the condition is true, it clears bits 0, 1, and 7 of DAT_0003c4d1 by ANDing
 *   with 0x83. It also clears these bits if bit 0 of DAT_0003c022 is not set. No callees
 *   are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void clear_flag_if_conditions_met(void)

{
  if ((((((IO8(0x3c440) != '\x04') && (IO8(0x3c440) != '\x05')) || (IO8(0x3c441) != '\0')) &&
       ((IO8(0x3c440) != '\x04' || (IO8(0x3c441) != '\x05')))) &&
      ((IO8(0x3c440) != '\x05' || (IO8(0x3c441) != '\x04')))) &&
     ((((IO8(0x3c441) != IO8(0x3c440) ||
        ((((IO8(0x3c440) == '\0' && (IO8(0x3c445) != IO8(0x3c444))) ||
          ((IO8(0x3c440) == '\x11' ||
           (((IO8(0x3c440) == '\x01' && ((IO8(0x3c410) & 0x20) != 0)) ||
            (IO8(0x3c472) != IO8(0x3c471))))))) ||
         ((IO16(0x3c49c) != IO16(0x3c126) || ((IO8(0x3c4df) & 8) != 0)))))) ||
       ((IO8(0x3c4de) & 1) != 0)) ||
      ((((IO8(0x3c000) & 0x10) == 0 || ((IO8(0x3c035) & 0x80) == 0)) ||
       (((IO8(0x3c000) & 0x20) == 0 || ((IO8(0x3c410) & 0x10) != 0)))))))) {
    IO8(0x3c4d1) = IO8(0x3c4d1) & 0x83;
  }
  if ((IO8(0x3c022) & 1) == 0) {
    IO8(0x3c4d1) = IO8(0x3c4d1) & 0x83;
  }
  return;
}
