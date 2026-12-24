/* @k10d check_flag_and_dispatch @ 0x000e1418
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Tests bit 5 of a global flag and conditionally calls two helper functions before
 *   returning another global value.
 * summary:
 *   The function checks if bit 5 (0x20) is set in DAT_0003c127. If set, it calls
 *   lens_read_bytes_if_enabled with arguments 0x33, a pointer to DAT_0003c100, and 0x10,
 *   followed by a call to lens_set_flag_byte_eq_8. It always returns the value stored in
 *   DAT_0003c122. The specific roles of the callees and the data globals are not
 *   determinable from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint8_t check_flag_and_dispatch(void)

{
  if ((BITS8(0x3c127).b5 != 0)) {
    lens_read_bytes_if_enabled(0x33,(volatile void *)&DAT_0003c100,0x10);
    lens_set_flag_byte_eq_8();
  }
  return IO8(0x3c122);
}
