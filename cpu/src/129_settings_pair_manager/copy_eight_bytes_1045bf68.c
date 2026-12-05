/* @k10d copy_eight_bytes_1045bf68 @ 0x1045bf68
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void copy_eight_bytes_1045bf68(uint32_t *dest,uint32_t *src)

{
  int byte_off;

  // byte_off is a raw byte offset (8,4,0) stepped down by one word per pass;
  // byte_off >> 2 is the word index, so dest[byte_off >> 2] lands at dest + byte_off.
  byte_off = 8;
  do {
    byte_off = byte_off + -4;
    *(uint32_t *)(byte_off + (int)dest) = *(uint32_t *)(byte_off + (int)src);
  } while (byte_off != 0);
  return;
}
