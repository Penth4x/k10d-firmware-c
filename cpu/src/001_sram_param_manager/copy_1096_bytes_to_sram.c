/* @k10d copy_1096_bytes_to_sram @ 0x100f0066
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void copy_1096_bytes_to_sram(void)

{
  int count;
  int next_count;

  /* Copy 1096 bytes from ROM 0x100f03c0 to SRAM 0x80000000,
   * iterating from the last byte down to the first.
   * Address decomposition: dest = 0x7fffffff + count, src = 0x100f03bf + count,
   * where count runs 1096..1, yielding dest 0x80000447..0x80000000 and
   * src 0x100f0807..0x100f03c0. */
  count = 0x448;
  do {
    next_count = count - 1;
    *(uint8_t *)(count + 0x7fffffff) = *(uint8_t *)(count + 0x100f03bf/*ROM*/);
    count = next_count;
  } while (next_count != 0);
  return;
}
