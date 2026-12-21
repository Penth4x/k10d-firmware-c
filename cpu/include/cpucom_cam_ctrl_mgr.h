#ifndef __K10D_CPUCOM_CAM_CTRL_MGR_H__
#define __K10D_CPUCOM_CAM_CTRL_MGR_H__

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"
#include "cpucom_cam_ctrl.h"

typedef struct CpucomCamCtrlMgr {
    uint32_t       vtable;   /* +0x00: 0x105b931c (cls_1059e380 base) */
    CpucomCamCtrl *cam_ctrl; /* +0x04: 0x50-byte CpucomCamCtrl */
    void          *aux_ctrl; /* +0x08: 0x14-byte cls_1061e19c */
} CpucomCamCtrlMgr;

_Static_assert(sizeof(CpucomCamCtrlMgr) == 0x0c, "CpucomCamCtrlMgr size");
_Static_assert(offsetof(CpucomCamCtrlMgr, vtable) == 0x00, "vtable");
_Static_assert(offsetof(CpucomCamCtrlMgr, cam_ctrl) == 0x04, "cam_ctrl");
_Static_assert(offsetof(CpucomCamCtrlMgr, aux_ctrl) == 0x08, "aux_ctrl");

uint32_t          cpucom_cam_ctrl_mgr_instance(void);
void              cpucom_cam_ctrl_mgr_init_children(CpucomCamCtrlMgr *self);
uint32_t          cpucom_cam_ctrl_mgr_start_children(CpucomCamCtrlMgr *self);
void              cpucom_cam_ctrl_mgr_release_children(CpucomCamCtrlMgr *self);
uint32_t          cpucom_cam_ctrl_mgr_noop_slot5(CpucomCamCtrlMgr *self);
CpucomCamCtrlMgr *cpucom_cam_ctrl_mgr_new(CpucomCamCtrlMgr *self);
void              cpucom_cam_ctrl_mgr_delete(CpucomCamCtrlMgr *self, uint flags);

#endif /* __K10D_CPUCOM_CAM_CTRL_MGR_H__ */
