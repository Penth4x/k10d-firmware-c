#ifndef __K10D_CPUCOM_CAM_CTRL_MGR_H__
#define __K10D_CPUCOM_CAM_CTRL_MGR_H__

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

uint32_t cpucom_cam_ctrl_mgr_instance(void);
void cpucom_cam_ctrl_mgr_init_children(cls_105b931c *param_1);
uint32_t cpucom_cam_ctrl_mgr_start_children(cls_105b931c *param_1);
void cpucom_cam_ctrl_mgr_release_children(cls_105b931c *param_1);
uint32_t cpucom_cam_ctrl_mgr_noop_slot5(uint32_t param_1);
cls_1059e380 * cpucom_cam_ctrl_mgr_new(cls_105b931c *obj);
void cpucom_cam_ctrl_mgr_delete(cls_105b931c *param_1,uint param_2);

#endif /* __K10D_CPUCOM_CAM_CTRL_MGR_H__ */
