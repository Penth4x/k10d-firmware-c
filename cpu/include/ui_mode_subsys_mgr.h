#ifndef K10D_UI_MODE_SUBSYS_MGR_H
#define K10D_UI_MODE_SUBSYS_MGR_H

#include <stdint.h>
#include "structs.h"

/*
 * UiModeSubsysMgr (cls_105642d8, 0x08 bytes, SDRAM singleton 0x8001a780).
 * Derives from SubsystemBase (cls_1059e380) and owns the UI mode controller
 * task (cls_10564150, 0xdc B); orchestrated by ModeCtrlSubsysMgr.
 */
typedef struct UiModeSubsysMgr {
    uint32_t      vtable;  /* +0x00: ROM vtable (0x105642d8) */
    cls_10564150 *ui_ctrl; /* +0x04: owned cls_10564150 (0xdc B) */
} UiModeSubsysMgr;
_Static_assert(sizeof(UiModeSubsysMgr) == 0x08, "UiModeSubsysMgr size");

UiModeSubsysMgr *ui_mode_subsys_mgr_get_instance(void);
void ui_mode_subsys_mgr_init(UiModeSubsysMgr *self);
uint32_t ui_mode_subsys_mgr_start(UiModeSubsysMgr *self);
void ui_mode_subsys_mgr_stop(UiModeSubsysMgr *self);
void ui_mode_subsys_mgr_launch_task(UiModeSubsysMgr *self);
UiModeSubsysMgr *ui_mode_subsys_mgr_new(UiModeSubsysMgr *self);
void ui_mode_subsys_mgr_delete(UiModeSubsysMgr *self, uint32_t flags);

#endif /* K10D_UI_MODE_SUBSYS_MGR_H */
