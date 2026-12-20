/* cpucom_cam_cmd_handler.h - Unit 200 Batch 1 Phase A
 * Auto-generated from 6 .c files.
 * Do not edit manually.
 */

#ifndef __UNIT200_CPUCOM_CAM_CMD_HANDLER__
#define __UNIT200_CPUCOM_CAM_CMD_HANDLER__

uint32_t * cpucom_cam_cmd_handler_new(uint32_t *param_1);
void cpucom_cam_cmd_handler_delete(cls_105b5524 *param_1, uint param_2);
uint32_t cpucom_cam_cmd_handler_init(int param_1, uint32_t param_x1);
uint32_t cpucom_cam_cmd_handler_start(uint32_t param_x0, uint32_t param_x1);
uint32_t cpucom_cam_cmd_handler_stop(uint32_t param_1);
uint32_t cpucom_cam_cmd_handler_dispatch(cls_105b5524 *param_1,uint32_t param_2,int param_3);

#endif /* __UNIT200_CPUCOM_CAM_CMD_HANDLER__ */
