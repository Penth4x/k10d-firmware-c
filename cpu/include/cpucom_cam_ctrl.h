#ifndef K10D_CPUCOM_CAM_CTRL_H
#define K10D_CPUCOM_CAM_CTRL_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "cpucom_channel_mgr.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct CpucomCamCtrl {
    uint32_t vtable_00;             /* +0x00 (DAT_105b9274 / cls_1059e4e0) */
    uint32_t vtable_04;             /* +0x04 (DAT_105b92b4 / cls_1059e478) */
    uint32_t vtable_08;             /* +0x08 (DAT_105b92cc / cls_1059e458) */
    CpucomCtrlChannel *ctrl_ch;     /* +0x0c (mgr->ctrl_ch) */
    CpucomCmd02Channel *cmd02_ch;   /* +0x10 (mgr->cmd02_ch) */
    CpucomCmd03Channel *cmd03_ch;   /* +0x14 (mgr->cmd03_ch) */
    CpucomDispChannel *disp_ch;     /* +0x18 (mgr->disp_ch) */
    CpucomStatusChannel *status_ch; /* +0x1c (mgr->status_ch) */
    CpucomStatusCtx *status_ctx;    /* +0x20 (mgr->status_ctx) */
    cls_105a2af8 evt_flag;          /* +0x24..+0x2b */
    cls_1059e288 lock;              /* +0x2c..+0x43 */
    void *tx_buf;                   /* +0x44 */
    void *rx_buf;                   /* +0x48 */
    uint8_t mode_pairs[2][2];       /* +0x4c..+0x4f */
} CpucomCamCtrl;

_Static_assert(sizeof(CpucomCamCtrl) == 0x50, "CpucomCamCtrl size");
_Static_assert(offsetof(CpucomCamCtrl, vtable_00) == 0x00, "CpucomCamCtrl.vtable_00");
_Static_assert(offsetof(CpucomCamCtrl, vtable_04) == 0x04, "CpucomCamCtrl.vtable_04");
_Static_assert(offsetof(CpucomCamCtrl, vtable_08) == 0x08, "CpucomCamCtrl.vtable_08");
_Static_assert(offsetof(CpucomCamCtrl, ctrl_ch) == 0x0c, "CpucomCamCtrl.ctrl_ch");
_Static_assert(offsetof(CpucomCamCtrl, cmd02_ch) == 0x10, "CpucomCamCtrl.cmd02_ch");
_Static_assert(offsetof(CpucomCamCtrl, cmd03_ch) == 0x14, "CpucomCamCtrl.cmd03_ch");
_Static_assert(offsetof(CpucomCamCtrl, disp_ch) == 0x18, "CpucomCamCtrl.disp_ch");
_Static_assert(offsetof(CpucomCamCtrl, status_ch) == 0x1c, "CpucomCamCtrl.status_ch");
_Static_assert(offsetof(CpucomCamCtrl, status_ctx) == 0x20, "CpucomCamCtrl.status_ctx");
_Static_assert(offsetof(CpucomCamCtrl, evt_flag) == 0x24, "CpucomCamCtrl.evt_flag");
_Static_assert(offsetof(CpucomCamCtrl, lock) == 0x2c, "CpucomCamCtrl.lock");
_Static_assert(offsetof(CpucomCamCtrl, tx_buf) == 0x44, "CpucomCamCtrl.tx_buf");
_Static_assert(offsetof(CpucomCamCtrl, rx_buf) == 0x48, "CpucomCamCtrl.rx_buf");
_Static_assert(offsetof(CpucomCamCtrl, mode_pairs) == 0x4c, "CpucomCamCtrl.mode_pairs");

CpucomCamCtrl *cpucom_cam_ctrl_new(CpucomCamCtrl *self);
void cpucom_cam_ctrl_delete(CpucomCamCtrl *self, uint param_2);
uint32_t cpucom_cam_ctrl_init(CpucomCamCtrl *self);
uint32_t cpucom_cam_ctrl_stub_one_a(void);
void cpucom_cam_ctrl_teardown(CpucomCamCtrl *self);
uint32_t cpucom_cam_ctrl_on_event(CpucomCamCtrl *self,int param_2);
uint32_t cpucom_cam_ctrl_stub_one_b(void);
uint32_t cpucom_cam_ctrl_stub_one_c(void);
int cpucom_cam_ctrl_send_ctrl_72_77(CpucomCamCtrl *self,int param_2);
int cpucom_cam_ctrl_dispatch_sr_cmd(CpucomCamCtrl *self,int param_2,int param_3);
int cpucom_cam_ctrl_send_ctrl_78_7a(CpucomCamCtrl *self,void *param_2,int param_3);
int cpucom_cam_ctrl_send_ctrl_7c_7d(CpucomCamCtrl *self,int param_2);
int cpucom_cam_ctrl_dispatch_ctx_req(CpucomCamCtrl *self,int param_2,int param_3,int param_4);
uint32_t cpucom_cam_ctrl_read_cmd03_status(CpucomCamCtrl *self,uint8_t *param_2,int param_3,int param_4);
int cpucom_cam_ctrl_config_cmd03(CpucomCamCtrl *self,uint32_t param_2,void *param_3,int param_4);
int cpucom_cam_ctrl_disp2f_01_a(CpucomCamCtrl *self,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_1f(CpucomCamCtrl *self,uint8_t param_2);
int cpucom_cam_ctrl_disp2f_01_b(CpucomCamCtrl *self,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_03(CpucomCamCtrl *self,uint8_t param_2,uint8_t param_3);
int cpucom_cam_ctrl_disp2f_0e(CpucomCamCtrl *self,uint32_t param_2);
int cpucom_cam_ctrl_disp2f_param(CpucomCamCtrl *self,uint32_t param_2);
uint32_t cpucom_cam_ctrl_query_body_status(CpucomCamCtrl *self);
int cpucom_cam_ctrl_disp2f_0c(CpucomCamCtrl *self,uint8_t param_2);
int cpucom_cam_ctrl_disp2f_0d(CpucomCamCtrl *self,uint param_2);
int cpucom_cam_ctrl_disp1f_2d(CpucomCamCtrl *self,uint8_t param_2);
int cpucom_cam_ctrl_disp2f_07(CpucomCamCtrl *self,uint32_t param_2,uint32_t param_3);
int cpucom_cam_ctrl_disp1f_2f(CpucomCamCtrl *self,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_05(CpucomCamCtrl *self,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_29(CpucomCamCtrl *self,int param_2,int param_3);
int cpucom_cam_ctrl_disp2f_var_a(CpucomCamCtrl *self,uint8_t param_2,int param_3);
int cpucom_cam_ctrl_disp2f_var_b(CpucomCamCtrl *self,uint32_t param_2,uint32_t param_3,int param_4);
int cpucom_cam_ctrl_disp2f_var_c(CpucomCamCtrl *self,uint8_t param_2,int param_3);
int cpucom_cam_ctrl_disp1f_02_payload(CpucomCamCtrl *self,uint param_2,int param_3);
int cpucom_cam_ctrl_disp1f_10_11(CpucomCamCtrl *self,ushort param_2,ushort param_3,int param_4);
int cpucom_cam_ctrl_disp1f_10(CpucomCamCtrl *self,ushort param_2,int param_3);
int cpucom_cam_ctrl_disp1f_11(CpucomCamCtrl *self,ushort param_2,int param_3);
int cpucom_cam_ctrl_disp1f_38_param(CpucomCamCtrl *self,uint param_2,int param_3);
int cpucom_cam_ctrl_disp2f_02_ae(CpucomCamCtrl *self,uint param_2,uint param_3);
int cpucom_cam_ctrl_disp2f_03_ae(CpucomCamCtrl *self,int param_2,uint param_3,int param_4);
int cpucom_cam_ctrl_disp2f_04_body(CpucomCamCtrl *self,short param_2,short param_3);
int cpucom_cam_ctrl_disp1f_27(CpucomCamCtrl *self,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_04(CpucomCamCtrl *self,uint8_t param_2);
uint32_t cpucom_cam_ctrl_query_ae_info(CpucomCamCtrl *self);
int cpucom_cam_ctrl_disp1f_06(CpucomCamCtrl *self,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_28(CpucomCamCtrl *self,uint8_t param_2);
int cpucom_cam_ctrl_disp2f_03(CpucomCamCtrl *self,int param_2,uint8_t param_3);
int cpucom_cam_ctrl_disp2f_02(CpucomCamCtrl *self,uint32_t param_2);
int cpucom_cam_ctrl_disp1f_02(CpucomCamCtrl *self,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_38(CpucomCamCtrl *self,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_39(CpucomCamCtrl *self,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_2e(CpucomCamCtrl *self,uint8_t param_2);
int cpucom_cam_ctrl_disp1f_0e(CpucomCamCtrl *self,uint8_t param_2);
void cpucom_cam_ctrl_build_snapshot(CpucomCamCtrl *self,void *param_2);
void cpucom_cam_ctrl_pack_mode_snapshot(CpucomCamCtrl *self,void *param_2,int param_3,uint8_t *param_4);
void cpucom_cam_ctrl_copy_tx_padded(CpucomCamCtrl *self,int param_2,int param_3,int param_4);
uint32_t cpucom_cam_ctrl_disp05_rx(CpucomCamCtrl *self,uint32_t param_2,uint32_t param_3);
int cpucom_cam_ctrl_disp06_settings(CpucomCamCtrl *self,int param_2);
uint32_t cpucom_cam_ctrl_apply_setting_deps(CpucomCamCtrl *self,void *param_2);
void cpucom_cam_ctrl_write_exposure_settings(CpucomCamCtrl *self,int param_2);
void cpucom_cam_ctrl_copy_mode_settings(CpucomCamCtrl *self,int param_2);
void cpucom_cam_ctrl_clear_mode_settings(CpucomCamCtrl *self,int param_2,int param_3);
void cpucom_cam_ctrl_clear_flag_60(CpucomCamCtrl *self, int param_2, uint32_t param_x2);
void cpucom_cam_ctrl_write_five_settings(CpucomCamCtrl *self,int param_2);
void cpucom_cam_ctrl_apply_setting_deps_wrap(CpucomCamCtrl *self,void *param_2);
uint32_t cpucom_cam_ctrl_mode_params_to_idx(CpucomCamCtrl *self,int param_2,int param_3,int param_4);
uint32_t cpucom_cam_ctrl_idx_to_mode_flags(CpucomCamCtrl *self,uint32_t param_2,uint8_t *param_3,uint8_t *param_4, uint8_t *param_5);
uint32_t cpucom_cam_ctrl_mode_flags_to_code(CpucomCamCtrl *self,int param_2,int param_3);
uint32_t cpucom_cam_ctrl_check_mode_conflict(CpucomCamCtrl *self,void *param_2,int param_3);
uint8_t cpucom_cam_ctrl_read_mode_table(CpucomCamCtrl *self,int param_2,uint8_t *param_3);

#endif /* K10D_CPUCOM_CAM_CTRL_H */
