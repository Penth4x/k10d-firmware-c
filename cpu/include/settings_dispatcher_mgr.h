/* ---------------------------------------------------------------------------
 * settings_dispatcher_mgr.h — SettingsDispatcherMgr singleton (vtable 0x105a8e3c, 0x08 B, 7 methods)
 *
 * Singleton at 0x80048758 (guard _DAT_80048760, atexit 0x8000feb4) owning
 * the SettingsDispatcher instance (Unit 152).
 * --------------------------------------------------------------------------- */
#ifndef SETTINGS_DISPATCHER_MGR_H
#define SETTINGS_DISPATCHER_MGR_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "settings_dispatcher.h"

typedef struct SettingsDispatcherMgr {
  uint32_t            vtable;     /* +0x00: &DAT_105a8e3c */
  SettingsDispatcher *dispatcher; /* +0x04: owned 0xc8-byte SettingsDispatcher */
} SettingsDispatcherMgr;

_Static_assert(offsetof(SettingsDispatcherMgr, vtable)     == 0x00, "SettingsDispatcherMgr.vtable");
_Static_assert(offsetof(SettingsDispatcherMgr, dispatcher) == 0x04, "SettingsDispatcherMgr.dispatcher");
_Static_assert(sizeof(SettingsDispatcherMgr)               == 0x08, "SettingsDispatcherMgr size");

SettingsDispatcherMgr *settings_disp_mgr_get_instance(void);
void                   settings_disp_mgr_init(SettingsDispatcherMgr *self);
uint32_t               settings_disp_mgr_start(SettingsDispatcherMgr *self);
void                   settings_disp_mgr_shutdown(SettingsDispatcherMgr *self);
void                   settings_disp_mgr_diag_stack(SettingsDispatcherMgr *self);
SettingsDispatcherMgr *settings_disp_mgr_new(SettingsDispatcherMgr *self);
void                   settings_disp_mgr_delete(SettingsDispatcherMgr *self, uint flags);

#endif /* SETTINGS_DISPATCHER_MGR_H */
