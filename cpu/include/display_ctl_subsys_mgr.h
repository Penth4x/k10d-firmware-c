#ifndef K10D_DISPLAY_CTL_SUBSYS_MGR_H
#define K10D_DISPLAY_CTL_SUBSYS_MGR_H

#include <stdint.h>
#include "irq_driver_base.h"

/*
 * DisplayCtlSubsysMgr (cls_105a0e48, 0x08 bytes, SDRAM singleton 0x8001ef60).
 * Derives from SubsystemBase (cls_1059e380) and owns the 0x5c001000..0x5c001004
 * display-control driver (cls_105a0df8, ServiceRegistry ID 0xa5).
 */
typedef struct DisplayCtlSubsysMgr {
    uint32_t     vtable; /* +0x00: ROM vtable (0x105a0e48) */
    ServiceBase *driver; /* +0x04: owned cls_105a0df8 driver */
} DisplayCtlSubsysMgr;
_Static_assert(sizeof(DisplayCtlSubsysMgr) == 0x8, "DisplayCtlSubsysMgr size");

DisplayCtlSubsysMgr *display_ctl_subsys_mgr_get_instance(void);
uint32_t display_ctl_subsys_mgr_init_driver(DisplayCtlSubsysMgr *self);
uint32_t display_ctl_subsys_mgr_start_driver(DisplayCtlSubsysMgr *self);
void display_ctl_subsys_mgr_stop_driver(DisplayCtlSubsysMgr *self);
DisplayCtlSubsysMgr *display_ctl_subsys_mgr_new(DisplayCtlSubsysMgr *self);
void display_ctl_subsys_mgr_delete(DisplayCtlSubsysMgr *self, uint32_t flags);

#endif /* K10D_DISPLAY_CTL_SUBSYS_MGR_H */
