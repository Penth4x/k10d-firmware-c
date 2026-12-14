/* @k10d update_state_pointer @ 0x000c6570
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates a state pointer by calling one of two helper functions based on a flag.
 * summary:
 *   Checks the flag at DAT_0003c3ac. If zero, calls add_signed_offset_by_mode; otherwise
 *   calls add_byte_offset_by_mode, passing DAT_0003c564 and 0. Stores the result in
 *   DAT_0003c47d, then copies it to DAT_0003c47e and DAT_0003c564. The specific role of the
 *   helper functions and the data structures is not determinable from the provided
 *   pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_state_pointer(void)

{
  if (IO8(0x3c3ac) == '\0') {
    IO8(0x3c47d) = add_signed_offset_by_mode(IO8(0x3c564),0);
  }
  else {
    IO8(0x3c47d) = add_byte_offset_by_mode(IO8(0x3c564),0);
  }
  IO8(0x3c47e) = IO8(0x3c47d);
  IO8(0x3c564) = IO8(0x3c47d);
  return;
}
