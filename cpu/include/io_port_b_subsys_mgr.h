#ifndef K10D_IO_PORT_B_SUBSYS_MGR_H
#define K10D_IO_PORT_B_SUBSYS_MGR_H

#include <stdint.h>
#include "irq_driver_base.h"

/*
 * IoPortBSubsysMgr (cls_105a0c74, 0x08 bytes, SDRAM singleton 0x8001ef30).
 * Derives from SubsystemBase (cls_1059e380) and owns the cls_105a0c1c I/O
 * port driver (ports 0x67/0x64, IRQ 0xd, ServiceRegistry ID 0xb3).
 */
typedef struct IoPortBSubsysMgr {
    uint32_t     vtable; /* +0x00: ROM vtable (0x105a0c74) */
    ServiceBase *driver; /* +0x04: owned cls_105a0c1c driver */
} IoPortBSubsysMgr;
_Static_assert(sizeof(IoPortBSubsysMgr) == 0x8, "IoPortBSubsysMgr size");

IoPortBSubsysMgr *io_port_b_subsys_mgr_get_instance(void);
uint32_t io_port_b_subsys_mgr_init_driver(IoPortBSubsysMgr *self);
uint32_t io_port_b_subsys_mgr_start_driver(IoPortBSubsysMgr *self);
void io_port_b_subsys_mgr_stop_driver(IoPortBSubsysMgr *self);
IoPortBSubsysMgr *io_port_b_subsys_mgr_new(IoPortBSubsysMgr *self);
void io_port_b_subsys_mgr_delete(IoPortBSubsysMgr *self, uint32_t flags);

#endif /* K10D_IO_PORT_B_SUBSYS_MGR_H */
