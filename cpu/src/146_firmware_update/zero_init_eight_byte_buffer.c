/* @k10d zero_init_eight_byte_buffer @ 0x104676ea
 * name: verified (structural evidence: heap_alloc(8) when NULL; zeroes first 8 bytes)
 * unit: 146_firmware_update
 * purpose:
 *   Allocates 8 bytes from the heap if buf is NULL, then zeroes the first 8 bytes.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void zero_init_eight_byte_buffer(void *raw_self)
{
  int i;

  if ((raw_self != (void *)0) ||
     (raw_self = (void *)heap_alloc((void *)8), raw_self != (void *)0)) {
    for (i = 0; i < 8; i++) {
      *(uint8_t *)((int)raw_self + i) = 0;
    }
  }
}
