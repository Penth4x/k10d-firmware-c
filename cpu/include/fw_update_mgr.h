/* ---------------------------------------------------------------------------
 * fw_update_mgr.h — FwUpdateMgr singleton (vtable 0x105a8994, 0x08 bytes, 6 methods)
 *
 * Singleton at 0x80048740 (guard _DAT_80048748, atexit 0x8000fe8c) owning
 * the FwUpdater instance (Unit 148).
 * --------------------------------------------------------------------------- */
#ifndef FW_UPDATE_MGR_H
#define FW_UPDATE_MGR_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "fw_updater.h"

typedef struct FwUpdateMgr {
  uint32_t   vtable;     /* +0x00: &DAT_105a8994 */
  FwUpdater *fw_updater; /* +0x04: owned 0x294-byte FwUpdater */
} FwUpdateMgr;

_Static_assert(offsetof(FwUpdateMgr, vtable)     == 0x00, "FwUpdateMgr.vtable");
_Static_assert(offsetof(FwUpdateMgr, fw_updater) == 0x04, "FwUpdateMgr.fw_updater");
_Static_assert(sizeof(FwUpdateMgr)               == 0x08, "FwUpdateMgr size");

FwUpdateMgr *fw_update_mgr_get_instance(void);
void         fw_update_mgr_init(FwUpdateMgr *self);
uint32_t     fw_update_mgr_start(FwUpdateMgr *self);
void         fw_update_mgr_shutdown(FwUpdateMgr *self);
FwUpdateMgr *fw_update_mgr_new(FwUpdateMgr *self);
void         fw_update_mgr_delete(FwUpdateMgr *self, uint flags);

#endif /* FW_UPDATE_MGR_H */
