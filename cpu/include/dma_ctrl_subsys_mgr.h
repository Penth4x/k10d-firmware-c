#ifndef K10D_DMA_CTRL_SUBSYS_MGR_H
#define K10D_DMA_CTRL_SUBSYS_MGR_H

#include <stdbool.h>
#include <stdint.h>
#include "irq_driver_base.h"

/*
 * DmaCtrlSubsysMgr (cls_105a0d28, 0x14 bytes, SDRAM singleton 0x8001ef3c).
 * Derives from SubsystemBase (cls_1059e380) and owns 4 FR-V DMA channel drivers
 * (cls_105a0cd0, register bases 0xd00/0xd20/0xd40/0xd60, IDs 0x9c..0x9f, IRQs 0x27..0x2a).
 */
typedef struct DmaCtrlSubsysMgr {
    uint32_t     vtable;      /* +0x00: ROM vtable (0x105a0d28) */
    ServiceBase *channels[4]; /* +0x04..+0x10: owned DMA channel drivers */
} DmaCtrlSubsysMgr;
_Static_assert(sizeof(DmaCtrlSubsysMgr) == 0x14, "DmaCtrlSubsysMgr size");

DmaCtrlSubsysMgr *dma_ctrl_subsys_mgr_get_instance(void);
uint32_t dma_ctrl_subsys_mgr_init_channels(DmaCtrlSubsysMgr *self);
bool dma_ctrl_subsys_mgr_start_channels(DmaCtrlSubsysMgr *self);
void dma_ctrl_subsys_mgr_stop_channels(DmaCtrlSubsysMgr *self);
DmaCtrlSubsysMgr *dma_ctrl_subsys_mgr_new(DmaCtrlSubsysMgr *self);
void dma_ctrl_subsys_mgr_delete(DmaCtrlSubsysMgr *self, uint32_t flags);

#endif /* K10D_DMA_CTRL_SUBSYS_MGR_H */
