#ifndef K10D_NOR_FLASH_SUBSYS_MGR_H
#define K10D_NOR_FLASH_SUBSYS_MGR_H

#include <stdint.h>
#include "irq_driver_base.h"

/*
 * NorFlashSubsysMgr (cls_105a1418, 0x08 bytes, SDRAM singleton 0x8002ef80).
 * Derives from SubsystemBase (cls_1059e380) and owns the NOR flash driver
 * (cls_105a13c8, 0x10 bytes, registered as ServiceRegistry ID 0xa7).
 */
typedef struct NorFlashSubsysMgr {
    uint32_t     vtable; /* +0x00: ROM vtable (0x105a1418) */
    ServiceBase *driver; /* +0x04: owned cls_105a13c8 NOR flash driver */
} NorFlashSubsysMgr;
_Static_assert(sizeof(NorFlashSubsysMgr) == 0x8, "NorFlashSubsysMgr size");

NorFlashSubsysMgr *nor_flash_subsys_mgr_get_instance(void);
uint32_t nor_flash_subsys_mgr_init_driver(NorFlashSubsysMgr *self);
uint32_t nor_flash_subsys_mgr_start_driver(NorFlashSubsysMgr *self);
void nor_flash_subsys_mgr_stop_driver(NorFlashSubsysMgr *self);
NorFlashSubsysMgr *nor_flash_subsys_mgr_new(NorFlashSubsysMgr *self);
void nor_flash_subsys_mgr_delete(NorFlashSubsysMgr *self, uint32_t flags);

#endif /* K10D_NOR_FLASH_SUBSYS_MGR_H */
