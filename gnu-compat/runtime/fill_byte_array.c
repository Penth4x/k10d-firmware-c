/* @k10d fill_byte_array @ 0x10545132
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "../runtime_decls.h"
/* funcs.h excluded: lib911 macros (3583ef12) rewrite these function names; runtime_decls.h supplies the surface (GNU-lane) */

void fill_byte_array(uint8_t *buf, uint8_t val, int n)

{
  bool positive;
  int i;

  /* Fill `n` bytes at `buf` with `val`, writing from the last byte backwards. */
  if (0 < n) {
    do {
      i = n + -1;
      positive = 0 < n;
      buf[i] = val;
      n = i;
    } while (positive && i != 0);
  }
  return;
}
