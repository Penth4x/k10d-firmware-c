#ifndef K10D_DISPLAY_ENGINE_SUBSYS_MGR_H
#define K10D_DISPLAY_ENGINE_SUBSYS_MGR_H

#include <stdint.h>
#include "irq_driver_base.h"

/*
 * DisplayEngineSubsysMgr (cls_105a1718, 0x0c bytes, SDRAM singleton 0x8002ef98).
 * Derives from SubsystemBase (cls_1059e380) and owns the primary display engine
 * driver (cls_105a1748, MMIO 0x40040000, ID 0xa2) and display layer mixer
 * driver (cls_105a16c8, MMIO 0x40040300, ID 0xa3).
 */
typedef struct DisplayEngineSubsysMgr {
    uint32_t     vtable;       /* +0x00: ROM vtable (0x105a1718) */
    ServiceBase *engine_drv;   /* +0x04: cls_105a1748 (ID 0xa2, 0x40040000) */
    ServiceBase *layer_drv;    /* +0x08: cls_105a16c8 (ID 0xa3, 0x40040300) */
} DisplayEngineSubsysMgr;
_Static_assert(sizeof(DisplayEngineSubsysMgr) == 0xc, "DisplayEngineSubsysMgr size");

DisplayEngineSubsysMgr *display_engine_subsys_mgr_get_instance(void);
void display_engine_subsys_mgr_init_drivers(DisplayEngineSubsysMgr *self);
uint32_t display_engine_subsys_mgr_start_drivers(DisplayEngineSubsysMgr *self);
void display_engine_subsys_mgr_stop_drivers(DisplayEngineSubsysMgr *self);
DisplayEngineSubsysMgr *display_engine_subsys_mgr_new(DisplayEngineSubsysMgr *self);
void display_engine_subsys_mgr_delete(DisplayEngineSubsysMgr *self, uint32_t flags);

#endif /* K10D_DISPLAY_ENGINE_SUBSYS_MGR_H */
