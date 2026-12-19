/* @k10d copy_bytes_unaligned @ 0x1046782a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 146_firmware_update (unit names are model-proposed)
 * purpose:
 *   Copies arg4 bytes from arg2 to raw_self using a 3-byte unrolled loop and a tail
 *   loop.
 * summary:
 *   The function performs a byte-wise memory copy of arg4 bytes from the source buffer
 *   at arg2 to the destination buffer at raw_self. It uses an unrolled loop that
 *   processes 3 bytes per iteration for the bulk of the data, followed by a tail loop to
 *   handle the remaining bytes. It returns the length arg4. It has no callees and is a
 *   standard utility routine, likely used within the firmware update module for data
 *   manipulation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int copy_bytes_unaligned(int raw_self,int arg2,uint32_t arg3,int arg4)

{
  int val1;
  int val2;
  int val3;
  
  val2 = 0;
  if (0 < arg4) {
    val1 = arg4 + -3;
    if (2 < val1) {
      do {
        *(uint8_t *)(val2 + raw_self) = *(uint8_t *)(val2 + arg2);
        val3 = val2 + 2;
        *(uint8_t *)(val2 + 1 + raw_self) = *(uint8_t *)(val2 + 1 + arg2);
        val2 = val2 + 3;
        val1 = val1 + -3;
        *(uint8_t *)(val3 + raw_self) = *(uint8_t *)(val3 + arg2);
      } while (-1 < val1);
    }
    for (val1 = val1 + 2; -1 < val1; val1 = val1 + -1) {
      *(uint8_t *)(val2 + raw_self) = *(uint8_t *)(val2 + arg2);
      val2 = val2 + 1;
    }
  }
  return arg4;
}
