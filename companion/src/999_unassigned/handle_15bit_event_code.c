/* @k10d handle_15bit_event_code @ 0x000e3950
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Processes a 15-bit event code by initializing state and dispatching to a handler or
 *   fallback routine.
 * summary:
 *   Checks if a global flag is clear and either a high bit is set in a status word or the
 *   input exceeds 0x7fff. If so, it calls an initialization routine, sets several global
 *   variables, and calls a handler with the lower 15 bits of the input. Otherwise, if a
 *   specific bit in a state word is clear, it calls a different routine. The function acts
 *   as a dispatcher for event codes based on global state flags.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void handle_15bit_event_code(uint param_1)

{
  byte bVar1;
  
  if ((IO8(0x3c3b8) == '\0') && (((IO8(0x3c4de) & 0x80) != 0 || (0x7fff < (int)param_1)))) {
    update_value_if_flags_set();
    IO16(0x146) = 0;
    IO16(0x142) = (ushort)IO8(0x3f51b) << 8;
    IO16(0x144) = 0;
    IO16(0x146) = 0x8c24;
    bVar1 = IO16(0x146);
    IO16(0x146) = bVar1 | 0x40;
    IO8(0x3c050) = IO8(0x3f51a);
    IO8(0x3c023) = IO8(0x3c023) | 4;
    forward_byte_with_flag(param_1 & 0x7fff);
  }
  if ((IO8(0x3c023) & 4) == 0) {
    clear_state_flags_and_notify();
  }
  return;
}
