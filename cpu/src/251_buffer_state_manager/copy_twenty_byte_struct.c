/* @k10d copy_twenty_byte_struct @ 0x104e039a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Copies a 20-byte structure from param_1 into a local buffer via a series of field
 *   copies.
 * summary:
 *   Initializes a 32-byte local buffer to zero. Calls copy_bytes_if_capacity_ok with the
 *   buffer and a 0x20 size, then calls copy_bytes_forward eight times to copy specific
 *   4-byte and 2-byte fields from param_1 into the local buffer. The function appears to be
 *   a serialization or copy routine for a fixed-size data structure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void copy_twenty_byte_struct(uint8_t *param_1,uint *param_2)

{
  uintptr_t sp;
  uint32_t buf[8];                  /* one 0x20-byte block: filled by copy_bytes_if_capacity_ok */
  buf[0] = 0;
  buf[1] = 0;
  buf[2] = 0;
  buf[3] = 0;
  buf[4] = 0;
  buf[5] = 0;
  buf[6] = 0;
  buf[7] = 0;
  copy_bytes_if_capacity_ok(param_2,buf,0x20,0);
  copy_bytes_forward(&buf[0],param_1,4);
  copy_bytes_forward((uint8_t *)((int)&buf[1] + 2),(uint8_t *)(param_1 + 4),(uint)(2));
  copy_bytes_forward(&buf[2],param_1 + 0xc,4);
  copy_bytes_forward(&buf[3],param_1 + 0x14,4);
  copy_bytes_forward(&buf[4],param_1 + 0x18,4);
  copy_bytes_forward(&buf[5],param_1 + 0x1c,4);
  copy_bytes_forward(&buf[6],param_1 + 0x20,4);
  copy_bytes_forward(&buf[7],param_1 + 0x24,4);
  return;
}
