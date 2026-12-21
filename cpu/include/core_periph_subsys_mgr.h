#ifndef K10D_CORE_PERIPH_SUBSYS_MGR_H
#define K10D_CORE_PERIPH_SUBSYS_MGR_H

#include <stdint.h>

/*
 * CorePeriphSubsysMgr (cls_105a0e78, 0x04 bytes, SDRAM singleton 0x8001ef6c).
 * Derives from SubsystemBase (cls_1059e380) and coordinates init/start/stop
 * across 11 core peripheral driver singletons in Unit 126.
 */
typedef struct CorePeriphSubsysMgr {
    uint32_t vtable; /* +0x00: ROM vtable (0x105a0e78) */
} CorePeriphSubsysMgr;
_Static_assert(sizeof(CorePeriphSubsysMgr) == 0x4, "CorePeriphSubsysMgr size");

CorePeriphSubsysMgr *core_periph_subsys_mgr_get_instance(void);
void core_periph_subsys_mgr_init_subsystems(void);
void core_periph_subsys_mgr_start_subsystems(void);
void core_periph_subsys_mgr_stop_subsystems(CorePeriphSubsysMgr *self);
CorePeriphSubsysMgr *core_periph_subsys_mgr_new(CorePeriphSubsysMgr *self);
void core_periph_subsys_mgr_delete(CorePeriphSubsysMgr *self, uint32_t flags);

#endif /* K10D_CORE_PERIPH_SUBSYS_MGR_H */
