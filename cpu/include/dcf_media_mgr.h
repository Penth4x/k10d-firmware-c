/* ---------------------------------------------------------------------------
 * dcf_media_mgr.h — DcfMediaMgr (vtable 0x105aa9dc, 0x08 bytes, singleton 0x800487ec: owns SD/DCF media handler cls_105aa8bc), 7 functions (Unit 168 DCF handlers)
 * --------------------------------------------------------------------------- */
#ifndef DCF_MEDIA_MGR_H
#define DCF_MEDIA_MGR_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct DcfMediaMgr {
  uint32_t vtable;         /* +0x00: vtable pointer (0x105aa9dc) */
  void    *media_handler;  /* +0x04: owned cls_105aa8bc SD/DCF media handler */
} DcfMediaMgr;

_Static_assert(offsetof(DcfMediaMgr, media_handler) == 0x04, "DcfMediaMgr.media_handler");
_Static_assert(sizeof(DcfMediaMgr) == 0x08, "DcfMediaMgr size");

uint32_t dcf_media_mgr_get_instance(void);
uint32_t dcf_media_mgr_init(DcfMediaMgr *self);
void dcf_media_mgr_start(DcfMediaMgr *self);
void dcf_media_mgr_stop(DcfMediaMgr *self);
void dcf_media_mgr_diag_stack(DcfMediaMgr *self);
DcfMediaMgr *dcf_media_mgr_new(DcfMediaMgr *self);
void dcf_media_mgr_delete(DcfMediaMgr *self, uint flags);

#endif /* DCF_MEDIA_MGR_H */
