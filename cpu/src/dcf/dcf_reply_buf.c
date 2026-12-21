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
void dcf_reply_buf_new(DcfReplyBuf *self)

{
  if ((self != (DcfReplyBuf *)0x0) ||
     (self = (DcfReplyBuf *)heap_alloc((void *)sizeof(DcfReplyBuf)), self != (DcfReplyBuf *)0x0)) {
    self->status = 0;
    self->err_code = 0;
    self->w8 = 0;
    self->wc = 0;
    self->flag_10 = 0;
  }
  return;
}

/* @k10d dcf_reply_buf_delete @ 0x10482f3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
void dcf_reply_buf_delete(DcfReplyBuf *self, uint flags)

{
  if ((self != (DcfReplyBuf *)0x0) && ((flags & 1) != 0)) {
    heap_free((void *)self);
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
void dcf_reply_buf_reset(DcfReplyBuf *self)

{
  self->status = 1;
  self->err_code = 0;
  self->w8 = 0;
  self->wc = 0;
  self->flag_10 = 0;
  return;
}
