/* ---------------------------------------------------------------------------
 * dcf_req_handler.h — DcfReqHandler (vtable 0x105aacd8, 0x04 bytes: base DCF command/event request handler), 28 functions (Unit 169 DCF subsystem)
 * --------------------------------------------------------------------------- */
#ifndef DCF_REQ_HANDLER_H
#define DCF_REQ_HANDLER_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct DcfReqHandler {
  uint32_t vtable;  /* +0x00: vtable pointer (0x105aacd8) */
} DcfReqHandler;

_Static_assert(sizeof(DcfReqHandler) == 4, "DcfReqHandler size");

DcfReqHandler *dcf_req_handler_new(DcfReqHandler *self);
void dcf_req_handler_delete(DcfReqHandler *self, uint flags);
uint32_t dcf_req_handler_init(void);
uint32_t dcf_req_handler_start(void);
DcfReqHandler *dcf_req_handler_stop(DcfReqHandler *self);
void dcf_req_handler_cmd_0x10000(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x10001(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x10002(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x10003(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x10004(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x10005(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x10006(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x10007(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x10009(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x10008_a(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x10008_b(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x10032(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x10033(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x10034(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x10036(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x10035(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x1000a(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x1000b(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x1000c(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x1000d(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x1000e(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_cmd_0x1000f(DcfReqHandler *self, int *resp_sink);
void dcf_req_handler_reply_unsupported(DcfReqHandler *self, int *resp_sink, uint32_t cmd_id);

#endif /* DCF_REQ_HANDLER_H */
