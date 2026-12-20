/* ---------------------------------------------------------------------------
 * service_menu_mgr.h — ServiceMenuMgr singleton (vtable 0x105b2d48, 0x08 bytes, 7 methods)
 *
 * Singleton at 0x80048934 (guard _DAT_8004893c, atexit 0x800102e8) managing
 * the ServiceMenuHost instance and pre-instantiating service-menu screens (Unit 180).
 * --------------------------------------------------------------------------- */
#ifndef SERVICE_MENU_MGR_H
#define SERVICE_MENU_MGR_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "service_menu_host.h"

typedef struct ServiceMenuMgr {
  uint32_t         vtable; /* +0x00: &DAT_105b2d48 */
  ServiceMenuHost *host;   /* +0x04: owned 0xac-byte ServiceMenuHost */
} ServiceMenuMgr;

_Static_assert(offsetof(ServiceMenuMgr, vtable) == 0x00, "ServiceMenuMgr.vtable");
_Static_assert(offsetof(ServiceMenuMgr, host)   == 0x04, "ServiceMenuMgr.host");
_Static_assert(sizeof(ServiceMenuMgr)           == 0x08, "ServiceMenuMgr size");

ServiceMenuMgr *svc_menu_mgr_get_instance(void);
uint32_t        svc_menu_mgr_init(ServiceMenuMgr *self);
uint32_t        svc_menu_mgr_start(ServiceMenuMgr *self);
void            svc_menu_mgr_shutdown(ServiceMenuMgr *self);
void            svc_menu_mgr_diag_stack(ServiceMenuMgr *self);
ServiceMenuMgr *svc_menu_mgr_new(ServiceMenuMgr *self);
void            svc_menu_mgr_delete(ServiceMenuMgr *self, uint flags);

#endif /* SERVICE_MENU_MGR_H */
