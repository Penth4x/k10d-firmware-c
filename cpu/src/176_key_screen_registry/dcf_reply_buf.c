/* ---------------------------------------------------------------------------
 * dcf_reply_buf.c — DcfReplyBuf (0x14-byte DCF/Format request reply payload buffer), 3 functions (Unit 176)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_reply_buf.h"

/* @k10d dcf_reply_buf_new @ 0x10482f0e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
void dcf_reply_buf_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x14), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    *(uint8_t *)(param_1 + 4) = 0;
  }
  return;
}

/* @k10d dcf_reply_buf_delete @ 0x10482f3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
void dcf_reply_buf_delete(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d dcf_reply_buf_reset @ 0x10482f54
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Sets the first word of a structure to 1 and zeroes the next 17 bytes.
 * summary:
 *   The function writes a 32-bit value of 1 to the first element of the memory block
 *   pointed to by param_1. It then explicitly zeroes the subsequent three 32-bit words and
 *   the following byte, clearing a total of 17 bytes after the initial flag. No other side
 *   effects or memory accesses are performed.
 * @end */
void dcf_reply_buf_reset(uint32_t *header)

{
  *header = 1;
  header[1] = 0;
  header[2] = 0;
  header[3] = 0;
  *(uint8_t *)&header[4] = 0;
  return;
}
