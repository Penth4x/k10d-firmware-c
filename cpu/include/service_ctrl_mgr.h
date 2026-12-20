/* ---------------------------------------------------------------------------
 * service_ctrl_mgr.h — ServiceCtrlMgr (vtable 0x105a97bc, 0x08 bytes, 7 methods)
 *
 * Singleton holder for ServiceCtrl (singleton at 0x80048778, guard 0x80048780,
 * atexit node 0x8000fedc; Unit 163).
 * --------------------------------------------------------------------------- */
#ifndef SERVICE_CTRL_MGR_H
#define SERVICE_CTRL_MGR_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "service_ctrl.h"

typedef struct ServiceCtrlMgr {
  uint32_t     vtable;  /* +0x00: &DAT_105a97bc */
  ServiceCtrl *ctrl;    /* +0x04: owned ServiceCtrl instance (0x58 bytes) */
} ServiceCtrlMgr;

_Static_assert(offsetof(ServiceCtrlMgr, vtable) == 0x00, "ServiceCtrlMgr.vtable");
_Static_assert(offsetof(ServiceCtrlMgr, ctrl)   == 0x04, "ServiceCtrlMgr.ctrl");
_Static_assert(sizeof(ServiceCtrlMgr)           == 0x08, "ServiceCtrlMgr size");

ServiceCtrlMgr *service_ctrl_mgr_get_instance(void);
void            service_ctrl_mgr_create_ctrl(ServiceCtrlMgr *self);
uint32_t        service_ctrl_mgr_start(ServiceCtrlMgr *self);
void            service_ctrl_mgr_destroy_ctrl(ServiceCtrlMgr *self);
uint32_t        service_ctrl_mgr_stub_noop(uint32_t self_raw);
ServiceCtrlMgr *service_ctrl_mgr_new(ServiceCtrlMgr *self);
void            service_ctrl_mgr_delete(ServiceCtrlMgr *self, uint flags);

#endif /* SERVICE_CTRL_MGR_H */
