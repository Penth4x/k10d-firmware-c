/* ---------------------------------------------------------------------------
 * dcf_reply_buf.h — DcfReplyBuf (0x14-byte DCF/Format request reply payload buffer), 3 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef DCF_REPLY_BUF_H
#define DCF_REPLY_BUF_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct DcfReplyBuf {
  uint32_t status;    /* +0x00 */
  uint32_t err_code;  /* +0x04 */
  uint32_t w8;        /* +0x08 */
  uint32_t wc;        /* +0x0c */
  uint8_t  flag_10;   /* +0x10 */
  uint8_t  _pad[3];   /* +0x11..+0x13 */
} DcfReplyBuf;

_Static_assert(offsetof(DcfReplyBuf, flag_10) == 0x10, "DcfReplyBuf.flag_10");
_Static_assert(sizeof(DcfReplyBuf) == 0x14, "DcfReplyBuf size");

void dcf_reply_buf_new(DcfReplyBuf *self);
void dcf_reply_buf_delete(DcfReplyBuf *self, uint flags);
void dcf_reply_buf_reset(DcfReplyBuf *self);

#endif /* DCF_REPLY_BUF_H */
