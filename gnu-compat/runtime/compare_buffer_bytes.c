/* @k10d compare_buffer_bytes @ 0x1054532e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "../runtime_decls.h"
/* funcs.h excluded: lib911 macros (3583ef12) rewrite these function names; runtime_decls.h supplies the surface (GNU-lane) */

int compare_buffer_bytes(const uint8_t *buf_a, const uint8_t *buf_b, int len)

{
  int idx;
  int diff;

  idx = -1;
  while( true ) {
    idx = idx + 1;
    if (len < 1) {
      return 0;
    }
    diff = buf_a[idx] - buf_b[idx];
    if (diff != 0) break;
    len = len + -1;
    if (buf_b[idx] == 0) {
      return 0;
    }
  }
  return diff;
}
