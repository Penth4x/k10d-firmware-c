/* ---------------------------------------------------------------------------
 * dcf_req_router.h — DcfReqRouter (vtable 0x105aac00, 0x18 bytes, derives DcfReqHandler: routes DCF commands between media/host/fallback handlers), 30 functions (Unit 168 DCF handlers)
 * --------------------------------------------------------------------------- */
#ifndef DCF_REQ_ROUTER_H
#define DCF_REQ_ROUTER_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"
#include "dcf_req_handler.h"
#include "cpucom_status_ctx.h"

typedef struct DcfReqRouter {
  DcfReqHandler    base_iface;       /* +0x00: vtable pointer (0x105aac00) */
  uint32_t         field_0x4;        /* +0x04 */
  void            *media_handler;    /* +0x08: SD/media DcfReqHandler */
  void            *host_handler;     /* +0x0c: tether/host DcfReqHandler */
  DcfReqHandler    fallback_handler; /* +0x10: default unsupported DcfReqHandler */
  CpucomStatusCtx *status_ctx;       /* +0x14: CpucomStatusCtx from CpucomChannelMgr+8 */
} DcfReqRouter;

_Static_assert(offsetof(DcfReqRouter, media_handler) == 0x08, "DcfReqRouter.media_handler");
_Static_assert(offsetof(DcfReqRouter, host_handler) == 0x0c, "DcfReqRouter.host_handler");
_Static_assert(offsetof(DcfReqRouter, fallback_handler) == 0x10, "DcfReqRouter.fallback_handler");
_Static_assert(offsetof(DcfReqRouter, status_ctx) == 0x14, "DcfReqRouter.status_ctx");
_Static_assert(sizeof(DcfReqRouter) == 0x18, "DcfReqRouter size");

DcfReqRouter *dcf_req_router_new(DcfReqRouter *self);
void dcf_req_router_delete(DcfReqRouter *self, uint flags);
uint32_t dcf_req_router_init(DcfReqRouter *self);
uint32_t dcf_req_router_start(void);
DcfReqRouter *dcf_req_router_stop(DcfReqRouter *self);
void dcf_req_router_cmd_0x10000(DcfReqRouter *self, uint32_t param_2, int param_3);
void dcf_req_router_cmd_0x10001(DcfReqRouter *self, uint32_t param_2, int param_3);
void dcf_req_router_cmd_0x10002(DcfReqRouter *self, uint32_t param_2, int param_3);
void dcf_req_router_cmd_0x10003(DcfReqRouter *self, uint32_t param_2, int param_3);
void dcf_req_router_cmd_0x10004(DcfReqRouter *self, uint32_t param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5);
void dcf_req_router_cmd_0x10005(DcfReqRouter *self, uint32_t param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5);
void dcf_req_router_cmd_0x10006(DcfReqRouter *self, uint32_t param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5, uint32_t param_6);
void dcf_req_router_cmd_0x10007(DcfReqRouter *self, uint32_t param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5);
void dcf_req_router_cmd_0x10009(DcfReqRouter *self, uint32_t param_2, uint32_t param_3, uint32_t param_4);
void dcf_req_router_cmd_0x10008_a(DcfReqRouter *self, uint32_t param_2, uint32_t param_3, uint32_t param_4);
void dcf_req_router_cmd_0x10008_b(DcfReqRouter *self, uint32_t param_2, uint32_t param_3, uint32_t param_4);
void dcf_req_router_cmd_0x10032(DcfReqRouter *self, uint32_t param_2, int param_3);
void dcf_req_router_cmd_0x10033(DcfReqRouter *self, uint32_t param_2, int param_3);
void dcf_req_router_cmd_0x10034(DcfReqRouter *self, uint32_t param_2, uint32_t param_3);
void dcf_req_router_cmd_0x10036(DcfReqRouter *self, uint32_t param_2, uint32_t param_3, uint32_t param_4);
void dcf_req_router_cmd_0x1000a(DcfReqRouter *self, uint32_t param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5);
void dcf_req_router_cmd_0x1000b(DcfReqRouter *self, uint32_t param_2, uint32_t param_3, uint32_t param_4);
void dcf_req_router_cmd_0x1000c(DcfReqRouter *self, uint32_t param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5);
void dcf_req_router_cmd_0x1000d(DcfReqRouter *self, uint32_t param_2, uint32_t param_3, uint32_t param_4);
void dcf_req_router_cmd_0x1000e(DcfReqRouter *self, uint32_t param_2, uint32_t param_3, uint32_t param_4);
void dcf_req_router_cmd_0x10035(DcfReqRouter *self, uint32_t param_2, uint32_t param_3, uint32_t param_4);
void dcf_req_router_cmd_0x1000f(DcfReqRouter *self, uint32_t param_2, uint32_t param_3, uint32_t param_4);
int dcf_req_router_select_handler(DcfReqRouter *self, int slot);
int dcf_req_router_get_media_or_fallback(DcfReqRouter *self, int slot);
uint32_t dcf_req_router_get_host_handler(DcfReqRouter *self);

#endif /* DCF_REQ_ROUTER_H */
