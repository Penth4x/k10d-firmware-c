#ifndef K10D_IRQ_MUX_SUBSYS_MGR_H
#define K10D_IRQ_MUX_SUBSYS_MGR_H

#include <stdint.h>
#include "structs.h"
#include "irq_driver_base.h"

/*
 * IrqMuxSubsysMgr (cls_105a08e0, 0x58 bytes, SDRAM singleton 0x8001ee54).
 * Derives from SubsystemBase (cls_1059e380) and owns:
 *   ext_irq_drivers[12]: 12 cls_105a0828 external IRQ drivers (8 on regs 0x40..0x42 + 4 on 0x38..0x3a)
 *   lock_a / lock_b:     2 embedded cls_105a2be0 RTOS mutexes shared by the two external IRQ banks
 *   mux_dispatchers[5]:  5 IrqMuxDriverBase peripheral IRQ-mux dispatchers (svc 0x0c..0x10, IRQs 0x25/24/20/23/22)
 */
typedef struct IrqMuxSubsysMgr {
    uint32_t          vtable;              /* +0x00: ROM vtable (0x105a08e0) */
    ServiceBase      *ext_irq_drivers[12]; /* +0x04..+0x30: 12 cls_105a0828 IRQ drivers */
    cls_105a2be0      lock_a;              /* +0x34..+0x3b: mutex for ext_irq_drivers[0..7] */
    cls_105a2be0      lock_b;              /* +0x3c..+0x43: mutex for ext_irq_drivers[8..11] */
    IrqMuxDriverBase *mux_dispatchers[5];  /* +0x44..+0x54: 5 peripheral IRQ-mux dispatchers */
} IrqMuxSubsysMgr;
_Static_assert(sizeof(IrqMuxSubsysMgr) == 0x58, "IrqMuxSubsysMgr size");

IrqMuxSubsysMgr *irq_mux_subsys_mgr_get_instance(void);
uint32_t irq_mux_subsys_mgr_init_drivers(IrqMuxSubsysMgr *self);
uint32_t irq_mux_subsys_mgr_start_drivers(IrqMuxSubsysMgr *self);
void irq_mux_subsys_mgr_stop_drivers(IrqMuxSubsysMgr *self);
IrqMuxSubsysMgr *irq_mux_subsys_mgr_new(IrqMuxSubsysMgr *self);
void irq_mux_subsys_mgr_delete(IrqMuxSubsysMgr *self, uint32_t flags);

#endif /* K10D_IRQ_MUX_SUBSYS_MGR_H */
