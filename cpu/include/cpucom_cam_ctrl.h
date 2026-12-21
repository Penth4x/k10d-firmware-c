#ifndef K10D_CPUCOM_CAM_CTRL_H
#define K10D_CPUCOM_CAM_CTRL_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

uint32_t * cpucom_cam_ctrl_new(uint32_t *param_1);
void cpucom_cam_ctrl_delete(cls_105b9274 *param_1,uint param_2);
uint32_t cpucom_cam_ctrl_init(cls_105b9274 *param_1);
uint32_t cpucom_cam_ctrl_stub_one_a(void);
void cpucom_cam_ctrl_teardown(cls_105b9274 *param_1);
uint32_t cpucom_cam_ctrl_on_event(cls_105b9274 *param_1,int param_2);
uint32_t cpucom_cam_ctrl_stub_one_b(void);
uint32_t cpucom_cam_ctrl_stub_one_c(void);
int cpucom_cam_ctrl_send_ctrl_72_77(int param_1,int param_2);
int cpucom_cam_ctrl_dispatch_sr_cmd(int param_1,int param_2,int param_3);
int cpucom_cam_ctrl_send_ctrl_78_7a(int param_1,void *param_2,int param_3);
int cpucom_cam_ctrl_send_ctrl_7c_7d(int param_1,int param_2);
int cpucom_cam_ctrl_dispatch_ctx_req(int param_1,int param_2,int param_3,int param_4);
uint32_t cpucom_cam_ctrl_read_cmd03_status(int param_1,uint8_t *param_2,int param_3,int param_4);
int cpucom_cam_ctrl_config_cmd03(int param_1,uint32_t param_2,void *param_3,int param_4);
int cpucom_cam_ctrl_disp2f_01_a(int param_1,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_1f(int param_1,uint8_t param_2);
int cpucom_cam_ctrl_disp2f_01_b(int param_1,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_03(int param_1,uint8_t param_2,uint8_t param_3);
int cpucom_cam_ctrl_disp2f_0e(int param_1,uint32_t param_2);
int cpucom_cam_ctrl_disp2f_param(int param_1,uint32_t param_2);
uint32_t cpucom_cam_ctrl_query_body_status(int param_1);
int cpucom_cam_ctrl_disp2f_0c(int param_1,uint8_t param_2);
int cpucom_cam_ctrl_disp2f_0d(int param_1,uint param_2);
int cpucom_cam_ctrl_disp1f_2d(int param_1,uint8_t param_2);
int cpucom_cam_ctrl_disp2f_07(int param_1,uint32_t param_2,uint32_t param_3);
int cpucom_cam_ctrl_disp1f_2f(int param_1,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_05(int param_1,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_29(int param_1,int param_2,int param_3);
int cpucom_cam_ctrl_disp2f_var_a(int param_1,uint8_t param_2,int param_3);
int cpucom_cam_ctrl_disp2f_var_b(int param_1,uint32_t param_2,uint32_t param_3,int param_4);
int cpucom_cam_ctrl_disp2f_var_c(int param_1,uint8_t param_2,int param_3);
int cpucom_cam_ctrl_disp1f_02_payload(int param_1,uint param_2,int param_3);
int cpucom_cam_ctrl_disp1f_10_11(int param_1,ushort param_2,ushort param_3,int param_4);
int cpucom_cam_ctrl_disp1f_10(int param_1,ushort param_2,int param_3);
int cpucom_cam_ctrl_disp1f_11(int param_1,ushort param_2,int param_3);
int cpucom_cam_ctrl_disp1f_38_param(int param_1,uint param_2,int param_3);
int cpucom_cam_ctrl_disp2f_02_ae(int param_1,uint param_2,uint param_3);
int cpucom_cam_ctrl_disp2f_03_ae(int param_1,int param_2,uint param_3,int param_4);
int cpucom_cam_ctrl_disp2f_04_body(int param_1,short param_2,short param_3);
int cpucom_cam_ctrl_disp1f_27(int param_1,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_04(int param_1,uint8_t param_2);
uint32_t cpucom_cam_ctrl_query_ae_info(int param_1);
int cpucom_cam_ctrl_disp1f_06(int param_1,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_28(int param_1,uint8_t param_2);
int cpucom_cam_ctrl_disp2f_03(int param_1,int param_2,uint8_t param_3);
int cpucom_cam_ctrl_disp2f_02(int param_1,uint32_t param_2);
int cpucom_cam_ctrl_disp1f_02(int param_1,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_38(int param_1,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_39(int param_1,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_2e(int param_1,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_0e(int param_1,uint8_t param_2);
void cpucom_cam_ctrl_build_snapshot(int param_1,void *param_2);
void cpucom_cam_ctrl_pack_mode_snapshot(int param_1,void *param_2,int param_3,uint8_t *param_4);
void cpucom_cam_ctrl_copy_tx_padded(int param_1,int param_2,int param_3,int param_4);
uint32_t cpucom_cam_ctrl_disp05_rx(int param_1,uint32_t param_2,uint32_t param_3);
int cpucom_cam_ctrl_disp06_settings(int param_1,int param_2);
uint32_t cpucom_cam_ctrl_apply_setting_deps(int param_1,void *param_2);
void cpucom_cam_ctrl_write_exposure_settings(int param_1,int param_2);
void cpucom_cam_ctrl_copy_mode_settings(uint32_t param_1,int param_2);
void cpucom_cam_ctrl_clear_mode_settings(uint32_t param_1,int param_2,int param_3);
void cpucom_cam_ctrl_clear_flag_60(uint32_t param_1, int param_2, uint32_t param_x2);
void cpucom_cam_ctrl_write_five_settings(int param_1,int param_2);
void cpucom_cam_ctrl_apply_setting_deps_wrap(int param_1,void *param_2);
uint32_t cpucom_cam_ctrl_mode_params_to_idx(uint32_t param_1,int param_2,int param_3,int param_4);
uint32_t cpucom_cam_ctrl_idx_to_mode_flags(uint32_t param_1,uint32_t param_2,uint8_t *param_3,uint8_t *param_4, uint8_t *param_5);
uint32_t cpucom_cam_ctrl_mode_flags_to_code(uint32_t param_1,int param_2,int param_3);
uint32_t cpucom_cam_ctrl_check_mode_conflict(uint32_t param_1,void *param_2,int param_3);
uint8_t cpucom_cam_ctrl_read_mode_table(int param_1,int param_2,uint8_t *param_3);

#endif /* K10D_CPUCOM_CAM_CTRL_H */
