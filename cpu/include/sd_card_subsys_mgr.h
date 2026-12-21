#ifndef K10D_SD_CARD_SUBSYS_MGR_H
#define K10D_SD_CARD_SUBSYS_MGR_H

#include <stdint.h>
#include "structs.h"
#include "irq_driver_base.h"

/*
 * SdCardSubsysMgr (cls_105a18b4, 0x24 bytes, SDRAM singleton 0x8002efa8).
 * Derives from SubsystemBase (cls_1059e380) and owns the SD/MMC card-slot
 * hardware drivers: 2 slot controllers (cls_105a1a84), 2 slot locks (0xc B
 * embedding cls_105a2be0), DMA ch3 helpers (cls_105c11c8/cls_105c1218 at
 * 0xd60..0xd7c), auxiliary service driver (cls_105c2120, svc 0xcd), and
 * IRQ mux binding (svc 0x0e).
 */
typedef struct SdCardSubsysMgr {
    uint32_t      vtable;       /* +0x00: ROM vtable (0x105a18b4) */
    ServiceBase  *slots[2];     /* +0x04..+0x08: 2 cls_105a1a84 slot controllers */
    cls_105a2be0 *slot_locks[2];/* +0x0c..+0x10: 2 heap-allocated 0xc-byte slot locks */
    ServiceBase  *dma_helper_a; /* +0x14: cls_105c11c8 (DMA 0xd60..0xd7c) */
    ServiceBase  *dma_helper_b; /* +0x18: cls_105c1218 (DMA 0xd60..0xd7c) */
    ServiceBase  *aux_driver;   /* +0x1c: cls_105c2120 (service ID 0xcd) */
    void         *irq_mux;      /* +0x20: ServiceRegistry entry 0x0e */
} SdCardSubsysMgr;
_Static_assert(sizeof(SdCardSubsysMgr) == 0x24, "SdCardSubsysMgr size");

SdCardSubsysMgr *sd_card_subsys_mgr_get_instance(void);
void sd_card_subsys_mgr_init(SdCardSubsysMgr *self);
uint32_t sd_card_subsys_mgr_start(SdCardSubsysMgr *self);
void sd_card_subsys_mgr_stop(SdCardSubsysMgr *self);
void sd_card_subsys_mgr_launch(SdCardSubsysMgr *self);
void sd_card_subsys_mgr_init_dma_a(SdCardSubsysMgr *self);
void sd_card_subsys_mgr_init_dma_b(SdCardSubsysMgr *self);
uint32_t sd_card_subsys_mgr_init_slot(SdCardSubsysMgr *self, int slot_idx);
uint32_t sd_card_subsys_mgr_init_aux_driver(SdCardSubsysMgr *self);
uint32_t sd_card_subsys_mgr_bind_slot_irq(SdCardSubsysMgr *self, int slot_idx);
SdCardSubsysMgr *sd_card_subsys_mgr_new(SdCardSubsysMgr *self);
void sd_card_subsys_mgr_delete(SdCardSubsysMgr *self, uint32_t flags);

#endif /* K10D_SD_CARD_SUBSYS_MGR_H */
