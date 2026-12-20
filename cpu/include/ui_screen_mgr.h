/* ──────────────────────────────────────────────────────────────────────
 * ui_screen_mgr.h — UiScreenMgr (cls_105b42fc, 0x4 bytes)
 * Unit 195: 7 methods. Real typed UiScreenMgr *self signatures.
 * ────────────────────────────────────────────────────────────────────── */
#ifndef UI_SCREEN_MGR_H
#define UI_SCREEN_MGR_H

#include <stdint.h>
#include "frv_intrinsics.h"

/* UiScreenMgr (cls_105b42fc) — 0x4 bytes: single vtable pointer */
typedef struct UiScreenMgr {
  const void *vtable;         /* +0x00 */
} UiScreenMgr;

_Static_assert(sizeof(UiScreenMgr) == 0x4, "UiScreenMgr must be 0x4 bytes");

/* ── UiScreenMgr methods (typed UiScreenMgr *self) ───────────────── */
void *ui_screen_mgr_get_instance(void);
bool ui_screen_mgr_check_ready(UiScreenMgr *self);
void ui_screen_mgr_invalidate(UiScreenMgr *self);
void ui_screen_mgr_dispatch(UiScreenMgr *self);
void ui_screen_mgr_diag_taskstack(UiScreenMgr *self);
UiScreenMgr *ui_screen_mgr_new(UiScreenMgr *obj);
void ui_screen_mgr_delete(UiScreenMgr *self, uint flags);

#endif /* UI_SCREEN_MGR_H */
