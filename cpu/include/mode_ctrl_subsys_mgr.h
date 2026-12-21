#ifndef K10D_MODE_CTRL_SUBSYS_MGR_H
#define K10D_MODE_CTRL_SUBSYS_MGR_H

#include <stdint.h>
#include "structs.h"

/*
 * ModeCtrlSubsysMgr (cls_105c14c8, 0x0c bytes, SDRAM singleton 0x80059f4c).
 * Derives from SubsystemBase (cls_1059e380) and owns the main mode controller
 * (cls_1059c10c, 0x15d4 B) and capture/mode helper (cls_105c1610, 0x190 B),
 * delegating also to the UI mode singleton at 0x1039fa94.
 */
typedef struct ModeCtrlSubsysMgr {
    uint32_t      vtable;      /* +0x00: ROM vtable (0x105c14c8) */
    cls_1059c10c *mode_ctrl;   /* +0x04: owned cls_1059c10c (0x15d4 B) */
    void         *mode_helper; /* +0x08: owned cls_105c1610 (0x190 B) */
} ModeCtrlSubsysMgr;
_Static_assert(sizeof(ModeCtrlSubsysMgr) == 0x0c, "ModeCtrlSubsysMgr size");

ModeCtrlSubsysMgr *mode_ctrl_subsys_mgr_get_instance(void);
void mode_ctrl_subsys_mgr_init(ModeCtrlSubsysMgr *self);
uint32_t mode_ctrl_subsys_mgr_start(ModeCtrlSubsysMgr *self, uint32_t arg);
void mode_ctrl_subsys_mgr_stop(ModeCtrlSubsysMgr *self);
void mode_ctrl_subsys_mgr_launch_tasks(ModeCtrlSubsysMgr *self);
ModeCtrlSubsysMgr *mode_ctrl_subsys_mgr_new(ModeCtrlSubsysMgr *self);
void mode_ctrl_subsys_mgr_delete(ModeCtrlSubsysMgr *self, uint32_t flags);

#endif /* K10D_MODE_CTRL_SUBSYS_MGR_H */
