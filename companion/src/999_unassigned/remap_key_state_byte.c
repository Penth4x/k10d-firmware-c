/* @k10d remap_key_state_byte @ 0x000d2ff2
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Reads a key state byte and rewrites it based on several modifier flag bytes.
 * summary:
 *   The function reads DAT_0003c12b and, depending on its value and the contents of
 *   modifier bytes (DAT_0003c10a-c, DAT_0003c10d-e, DAT_0003c107, DAT_0003c101), overwrites
 *   DAT_0003c12b with a different byte value. It also sets DAT_0003cd62 to 0x14, points
 *   DAT_0003cd68 to DAT_000fb0ea, and calls lookup_next_byte_in_table before the remapping
 *   logic. Finally, it calls set_state_byte_from_flags with a masked value from
 *   DAT_0003c102.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void remap_key_state_byte(void)

{
  IO8(0x3cd63) = IO8(0x3c102) & 0xf8;
  IO8(0x3cd62) = 0x14;
  IO32(0x3cd68) = (uint32_t)(&DAT_000fb0ea);
  lookup_next_byte_in_table((volatile void *)&DAT_0003c12b);
  if (IO8(0x3c12b) == '\x16') {
    if (IO8(0x3c10d) == 'A') {
      IO8(0x3c12b) = '\x13';
    }
    else if (IO8(0x3c10e) == 'c') {
      IO8(0x3c12b) = '\x14';
    }
    else if (IO8(0x3c10c) == '\x02') {
      IO8(0x3c12b) = '2';
    }
  }
  else if (IO8(0x3c12b) == '\x1c') {
    if (IO8(0x3c10c) == '\x03') {
      IO8(0x3c12b) = '/';
    }
    else if (IO8(0x3c101) == 0x94) {
      IO8(0x3c12b) = -1;
    }
  }
  else if (IO8(0x3c12b) == '\x1e') {
    if (IO8(0x3c10c) == '\x01') {
      IO8(0x3c12b) = '\x1f';
    }
    else if ((IO8(0x3c10a) == 'h') || (IO8(0x3c10a) == 'q')) {
      IO8(0x3c12b) = '\x15';
    }
  }
  else if (IO8(0x3c12b) == '\x19') {
    if (IO8(0x3c10a) == 'x') {
      IO8(0x3c12b) = '\x17';
    }
    else if (IO8(0x3c10c) == '\x02') {
      IO8(0x3c12b) = '0';
    }
  }
  else if (IO8(0x3c12b) == '\x18') {
    if (IO8(0x3c10a) == 'x') {
      IO8(0x3c12b) = '-';
    }
    else if (IO8(0x3c10c) == '\x01') {
      IO8(0x3c12b) = -1;
    }
  }
  else if ((IO8(0x3c12b) == '\x1a') && (IO8(0x3c107) == 'A')) {
    IO8(0x3c12b) = '1';
  }
  set_state_byte_from_flags(IO8(0x3cd63));
  return;
}
