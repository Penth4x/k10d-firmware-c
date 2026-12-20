/* ---------------------------------------------------------------------------
 * dcf_reply_buf.h — DcfReplyBuf (0x14-byte DCF/Format request reply payload buffer), 3 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef DCF_REPLY_BUF_H
#define DCF_REPLY_BUF_H

#include "frv_intrinsics.h"
#include "structs.h"

void dcf_reply_buf_new(uint32_t *param_1);
void dcf_reply_buf_delete(void *param_1,uint param_2);
void dcf_reply_buf_reset(uint32_t *header);

#endif /* DCF_REPLY_BUF_H */
