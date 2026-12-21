#ifndef K10D_MULTI_TIMER_SUBSYS_MGR_H
#define K10D_MULTI_TIMER_SUBSYS_MGR_H

#include <stdint.h>
#include "structs.h"
#include "irq_driver_base.h"

/*
 * MultiTimerSubsysMgr (cls_105a0a54, 0x50 bytes, SDRAM singleton 0x8001eeb0).
 * Derives from SubsystemBase (cls_1059e380) and owns 12 multi-channel timer/PPG
 * drivers (cls_105a09fc, 3 groups x 4 channels across MMIO 0x5c003000..0x5c003150,
 * ServiceRegistry IDs 0x90..0x9b, IRQ events 0x31..0x3c) plus 3 per-group mutexes.
 * Slot channels[12] is reserved/NULL in stock init and scanned in start/stop.
 */
typedef struct MultiTimerSubsysMgr {
    uint32_t     vtable;       /* +0x00: ROM vtable (0x105a0a54) */
    ServiceBase *channels[13]; /* +0x04..+0x34: 12 active cls_105a09fc + 1 spare slot */
    cls_105a2be0 locks[3];     /* +0x38..+0x4f: 3 per-group RTOS mutexes */
} MultiTimerSubsysMgr;
_Static_assert(sizeof(MultiTimerSubsysMgr) == 0x50, "MultiTimerSubsysMgr size");

MultiTimerSubsysMgr *multi_timer_subsys_mgr_get_instance(void);
uint32_t multi_timer_subsys_mgr_init_channels(MultiTimerSubsysMgr *self);
uint32_t multi_timer_subsys_mgr_start_channels(MultiTimerSubsysMgr *self);
void multi_timer_subsys_mgr_stop_channels(MultiTimerSubsysMgr *self);
MultiTimerSubsysMgr *multi_timer_subsys_mgr_new(MultiTimerSubsysMgr *self);
void multi_timer_subsys_mgr_delete(MultiTimerSubsysMgr *self, uint32_t flags);

#endif /* K10D_MULTI_TIMER_SUBSYS_MGR_H */
