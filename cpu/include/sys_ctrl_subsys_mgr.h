#ifndef K10D_SYS_CTRL_SUBSYS_MGR_H
#define K10D_SYS_CTRL_SUBSYS_MGR_H

#include <stdint.h>
#include "irq_driver_base.h"

/*
 * SysCtrlSubsysMgr (cls_105a0db4, 0x08 bytes, SDRAM singleton 0x8001ef54).
 * Derives from SubsystemBase (cls_1059e380) and owns the 0x5c000000..0x5c000018
 * system control driver (cls_105a0d5c, IRQ 0x49, ServiceRegistry ID 0xa6).
 */
typedef struct SysCtrlSubsysMgr {
    uint32_t     vtable; /* +0x00: ROM vtable (0x105a0db4) */
    ServiceBase *driver; /* +0x04: owned cls_105a0d5c driver */
} SysCtrlSubsysMgr;
_Static_assert(sizeof(SysCtrlSubsysMgr) == 0x8, "SysCtrlSubsysMgr size");

SysCtrlSubsysMgr *sys_ctrl_subsys_mgr_get_instance(void);
uint32_t sys_ctrl_subsys_mgr_init_driver(SysCtrlSubsysMgr *self);
uint32_t sys_ctrl_subsys_mgr_start_driver(SysCtrlSubsysMgr *self);
void sys_ctrl_subsys_mgr_stop_driver(SysCtrlSubsysMgr *self);
SysCtrlSubsysMgr *sys_ctrl_subsys_mgr_new(SysCtrlSubsysMgr *self);
void sys_ctrl_subsys_mgr_delete(SysCtrlSubsysMgr *self, uint32_t flags);

#endif /* K10D_SYS_CTRL_SUBSYS_MGR_H */
