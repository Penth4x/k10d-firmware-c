#ifndef K10D_RELOAD_TIMER_SUBSYS_MGR_H
#define K10D_RELOAD_TIMER_SUBSYS_MGR_H

#include <stdint.h>
#include "irq_driver_base.h"

/*
 * ReloadTimerSubsysMgr (cls_105a06e8, 0x1c bytes, SDRAM singleton 0x8001ee34).
 * Derives from SubsystemBase (cls_1059e380) and owns 6 timer drivers:
 *   channels[0..1]: 2 base timers (cls_105a04cc, regs 0x50..0x5e, IDs 0x8a..0x8b, IRQs 9..10)
 *   channels[2..5]: 4 reload timers (cls_105a05a0, 0x5c002000..3c, IDs 0x8c..0x8f, IRQs 0x2c..0x2f)
 */
typedef struct ReloadTimerSubsysMgr {
    uint32_t     vtable;      /* +0x00: ROM vtable (0x105a06e8) */
    ServiceBase *channels[6]; /* +0x04..+0x18: owned timer drivers */
} ReloadTimerSubsysMgr;
_Static_assert(sizeof(ReloadTimerSubsysMgr) == 0x1c, "ReloadTimerSubsysMgr size");

ReloadTimerSubsysMgr *reload_timer_subsys_mgr_get_instance(void);
uint32_t reload_timer_subsys_mgr_init_channels(ReloadTimerSubsysMgr *self);
uint32_t reload_timer_subsys_mgr_start_channels(ReloadTimerSubsysMgr *self);
void reload_timer_subsys_mgr_stop_channels(ReloadTimerSubsysMgr *self);
ReloadTimerSubsysMgr *reload_timer_subsys_mgr_new(ReloadTimerSubsysMgr *self);
void reload_timer_subsys_mgr_delete(ReloadTimerSubsysMgr *self, uint32_t flags);

#endif /* K10D_RELOAD_TIMER_SUBSYS_MGR_H */
