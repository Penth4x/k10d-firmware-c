/* ---------------------------------------------------------------------------
 * dcf_req_router.h — DcfReqRouter (vtable 0x105aac00, 0x18 bytes, derives DcfReqHandler: routes DCF commands between media/host/fallback handlers), 30 functions (Unit 168 DCF handlers)
 * --------------------------------------------------------------------------- */
#ifndef DCF_REQ_ROUTER_H
#define DCF_REQ_ROUTER_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t * dcf_req_router_new(cls_105aac00 *_self_p1);
void dcf_req_router_delete(cls_105aac00 *param_1, uint param_2);
uint32_t dcf_req_router_init(cls_105aac00 *param_1);
uint32_t dcf_req_router_start(void);
uint32_t dcf_req_router_stop(uint32_t param_1);
void dcf_req_router_cmd_0x10000(cls_105aac00 *param_1,uint32_t param_2,int param_3);
void dcf_req_router_cmd_0x10001(cls_105aac00 *param_1,uint32_t param_2,int param_3);
void dcf_req_router_cmd_0x10002(cls_105aac00 *param_1,uint32_t param_2,int param_3);
void dcf_req_router_cmd_0x10003(cls_105aac00 *param_1,uint32_t param_2,int param_3);
void dcf_req_router_cmd_0x10004(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4, uint32_t param_5);
void dcf_req_router_cmd_0x10005(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4, uint32_t param_5);
void dcf_req_router_cmd_0x10006(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4, uint32_t param_5,uint32_t param_6);
void dcf_req_router_cmd_0x10007(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4, uint32_t param_5);
void dcf_req_router_cmd_0x10009(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void dcf_req_router_cmd_0x10008_a(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void dcf_req_router_cmd_0x10008_b(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void dcf_req_router_cmd_0x10032(cls_105aac00 *param_1,uint32_t param_2,int param_3);
void dcf_req_router_cmd_0x10033(cls_105aac00 *param_1,uint32_t param_2,int param_3);
void dcf_req_router_cmd_0x10034(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3);
void dcf_req_router_cmd_0x10036(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void dcf_req_router_cmd_0x1000a(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4, uint32_t param_5);
void dcf_req_router_cmd_0x1000b(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void dcf_req_router_cmd_0x1000c(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4, uint32_t param_5);
void dcf_req_router_cmd_0x1000d(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void dcf_req_router_cmd_0x1000e(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void dcf_req_router_cmd_0x10035(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void dcf_req_router_cmd_0x1000f(cls_105aac00 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
int dcf_req_router_select_handler(int param_1,int param_2);
int dcf_req_router_get_media_or_fallback(void *param_1,int param_2);
uint32_t dcf_req_router_get_host_handler(void *param_1);

#endif /* DCF_REQ_ROUTER_H */
