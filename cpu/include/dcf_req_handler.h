/* ---------------------------------------------------------------------------
 * dcf_req_handler.h — DcfReqHandler (vtable 0x105aacd8, 0x04 bytes: base DCF command/event request handler), 28 functions (Unit 169 DCF subsystem)
 * --------------------------------------------------------------------------- */
#ifndef DCF_REQ_HANDLER_H
#define DCF_REQ_HANDLER_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t * dcf_req_handler_new(uint32_t *param_1);
void dcf_req_handler_delete(cls_105aacd8 *param_1, uint param_2);
uint32_t dcf_req_handler_init(void);
uint32_t dcf_req_handler_start(void);
uint32_t dcf_req_handler_stop(uint32_t param_1);
void dcf_req_handler_cmd_0x10000(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x10001(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x10002(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x10003(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x10004(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x10005(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x10006(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x10007(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x10009(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x10008_a(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x10008_b(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x10032(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x10033(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x10034(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x10036(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x10035(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x1000a(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x1000b(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x1000c(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x1000d(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x1000e(uint32_t param_1,int *param_2);
void dcf_req_handler_cmd_0x1000f(uint32_t param_1,int *param_2);
void dcf_req_handler_reply_unsupported(uint32_t param_1,int *param_2,uint32_t param_3);

#endif /* DCF_REQ_HANDLER_H */
