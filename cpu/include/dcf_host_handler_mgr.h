/* ---------------------------------------------------------------------------
 * dcf_host_handler_mgr.h — DcfHostHandlerMgr (vtable 0x105aabd0, 0x08 bytes, singleton 0x800487f8: owns DcfHostHandler), 7 functions (Unit 168 DCF handlers)
 * --------------------------------------------------------------------------- */
#ifndef DCF_HOST_HANDLER_MGR_H
#define DCF_HOST_HANDLER_MGR_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"
#include "dcf_host_handler.h"

typedef struct DcfHostHandlerMgr {
  uint32_t        vtable;        /* +0x00: vtable pointer (0x105aabd0) */
  DcfHostHandler *host_handler;  /* +0x04: owned DcfHostHandler */
} DcfHostHandlerMgr;

_Static_assert(offsetof(DcfHostHandlerMgr, host_handler) == 0x04, "DcfHostHandlerMgr.host_handler");
_Static_assert(sizeof(DcfHostHandlerMgr) == 0x08, "DcfHostHandlerMgr size");

uint32_t dcf_host_handler_mgr_get_instance(void);
void dcf_host_handler_mgr_init(DcfHostHandlerMgr *self);
void dcf_host_handler_mgr_start(DcfHostHandlerMgr *self);
void dcf_host_handler_mgr_stop(DcfHostHandlerMgr *self);
void dcf_host_handler_mgr_diag_stack(DcfHostHandlerMgr *self);
DcfHostHandlerMgr *dcf_host_handler_mgr_new(DcfHostHandlerMgr *self);
void dcf_host_handler_mgr_delete(DcfHostHandlerMgr *self, uint flags);

#endif /* DCF_HOST_HANDLER_MGR_H */
