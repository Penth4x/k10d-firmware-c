#ifndef K10D_IO_PORT_A_SUBSYS_MGR_H
#define K10D_IO_PORT_A_SUBSYS_MGR_H

#include <stdint.h>
#include "irq_driver_base.h"

/*
 * IoPortASubsysMgr (cls_105a0bec, 0x08 bytes, SDRAM singleton 0x8001ef24).
 * Derives from SubsystemBase (cls_1059e380) and owns the cls_105a0b94 I/O
 * port driver (ports 0x60..0x63/0x66, IRQs 0xb/0xc, ServiceRegistry ID 0xb2).
 */
typedef struct IoPortASubsysMgr {
    uint32_t     vtable; /* +0x00: ROM vtable (0x105a0bec) */
    ServiceBase *driver; /* +0x04: owned cls_105a0b94 driver */
} IoPortASubsysMgr;
_Static_assert(sizeof(IoPortASubsysMgr) == 0x8, "IoPortASubsysMgr size");

IoPortASubsysMgr *io_port_a_subsys_mgr_get_instance(void);
uint32_t io_port_a_subsys_mgr_init_driver(IoPortASubsysMgr *self);
uint32_t io_port_a_subsys_mgr_start_driver(IoPortASubsysMgr *self);
void io_port_a_subsys_mgr_stop_driver(IoPortASubsysMgr *self);
IoPortASubsysMgr *io_port_a_subsys_mgr_new(IoPortASubsysMgr *self);
void io_port_a_subsys_mgr_delete(IoPortASubsysMgr *self, uint32_t flags);

#endif /* K10D_IO_PORT_A_SUBSYS_MGR_H */
