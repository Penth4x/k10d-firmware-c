#ifndef OSD_SURFACE_MGR_H
#define OSD_SURFACE_MGR_H
#include <stdint.h>
#include "frv_intrinsics.h"
#include "osd_triple_buffer.h"

/* ── OsdSurfaceMgr (8-byte pair buffer at 0x80048eec) ───────────────── */
/* Stock layout:
 *   +0x00 yuv420_buf  : pointer to OsdTripleBufferYuv420 (or NULL)
 *   +0x04 yuv_alpha_buf: pointer to OsdTripleBufferYuvAlpha (or NULL)
 */

typedef struct OsdSurfaceMgr {
  uint32_t yuv420_buf;      /* +0x00: pointer to Yuv420 triple-buffer    */
  uint32_t yuv_alpha_buf;   /* +0x04: pointer to YuvAlpha triple-buffer  */
} OsdSurfaceMgr;

_Static_assert(sizeof(OsdSurfaceMgr) == 8, "OsdSurfaceMgr must be 8 bytes");
_Static_assert(offsetof(OsdSurfaceMgr, yuv420_buf) == 0x00, "yuv420_buf at +0x00");
_Static_assert(offsetof(OsdSurfaceMgr, yuv_alpha_buf) == 0x04, "yuv_alpha_buf at +0x04");

/* ── OsdSurfaceMgr methods ──────────────────────────────────────────── */
uint32_t osd_surface_mgr_get_instance(void);
OsdSurfaceMgr *osd_surface_mgr_alloc_pair(OsdSurfaceMgr *self);
void osd_surface_mgr_dispatch(OsdSurfaceMgr *self, int arg2);
void osd_surface_mgr_invalidate_both(OsdSurfaceMgr *self);
void osd_tb_free_if_flagged(int self, uint flags);

#endif /* OSD_SURFACE_MGR_H */
