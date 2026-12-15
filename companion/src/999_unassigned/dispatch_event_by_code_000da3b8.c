/* @k10d dispatch_event_by_code_000da3b8 @ 0x000da3b8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Routes execution to one of three handlers based on byte values in DAT_0003c492 and
 *   DAT_0003c493.
 * summary:
 *   The function checks specific bit flags in DAT_0003c589 and DAT_0003c58b to determine
 *   which branch to take. It compares byte values at DAT_0003c492 and DAT_0003c493 against
 *   constants like 0x0a, 0x0d, 0x06, 0x16, 0x10, 0x04, and 0x05. Depending on the match, it
 *   calls compute_clamped_index_000c4a06, initialize_interrupt_context, or FUN_000dab0e,
 *   and always calls set_flag_bits_and_clear_counters at the end.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_event_by_code_000da3b8(void)

{
  if ((((BITS8(0x3c589).b0 == 0)) || ((BITS8(0x3c58b).b1 == 0))) || ((BITS8(0x3c58b).b3 != 0))) {
    if (IO8(0x3c493) == '\n') {
      IO16(0x3c19c) = compute_clamped_index_000c4a06();
    }
    else if ((((BITS8(0x3c193).b0 != 0)) && ((BITS8(0x3c58b).b1 != 0))) && ((BITS8(0x3c58b).b3 == 0)))
    {
      initialize_interrupt_context();
    }
  }
  else if (((IO8(0x3c492) == '\r') || (IO8(0x3c492) == '\x06')) || (IO8(0x3c492) == '\x16')) {
    IO16(0x3c19c) = compute_clamped_index_000c4a06();
  }
  else if (IO8(0x3c492) != '\x10') {
    if ((IO8(0x3c492) == '\x04') || (IO8(0x3c492) == '\x05')) {
      FUN_000dab0e();
    }
    else {
      initialize_interrupt_context();
    }
  }
  set_flag_bits_and_clear_counters();
  return;
}
