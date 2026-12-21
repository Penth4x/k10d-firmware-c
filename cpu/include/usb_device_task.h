#ifndef K10D_USB_DEVICE_TASK_H
#define K10D_USB_DEVICE_TASK_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint32_t * usb_device_task_new(uint32_t *param_1);
void usb_device_task_delete(cls_105b7f68 *param_1,uint param_2);
bool usb_device_task_alloc(cls_105b7f68 *param_1);
uint32_t usb_device_task_start(cls_105b7f68 *param_1);
void usb_device_task_teardown(cls_105b7f68 *param_1);
void usb_device_task_sig_040000(cls_105b7f68 *param_1,uint32_t param_2);
void usb_device_task_sig_080000(cls_105b7f68 *param_1);
void usb_device_task_sig_100000(cls_105b7f68 *param_1);
void usb_device_task_sig_200000(cls_105b7f68 *param_1,uint32_t param_2);
void usb_device_task_sig_400000(cls_105b7f68 *param_1);
void usb_device_task_sig_000001(cls_105b7f68 *param_1);
void usb_device_task_sig_000002(cls_105b7f68 *param_1);
void usb_device_task_sig_000004(cls_105b7f68 *param_1);
void usb_device_task_sig_000008(cls_105b7f68 *param_1);
void usb_device_task_sig_000010(cls_105b7f68 *param_1);
void usb_device_task_sig_000020(cls_105b7f68 *param_1);
bool usb_device_task_msc_stage_ctrl(cls_105b7f68 *param_1,uint32_t *param_2,uint32_t param_3);
void usb_device_task_sig_000080(cls_105b7f68 *param_1);
void usb_device_task_sig_000100(cls_105b7f68 *param_1);
bool usb_device_task_ptp_stage_ctrl(cls_105b7f68 *param_1,uint32_t *param_2,uint32_t param_3);
bool usb_device_task_set_hdc(int param_1,int param_2);
uint32_t usb_device_task_set_desc_mgr(int param_1,int param_2);
void usb_device_task_msc_rx(cls_105b7f68 *param_1,uint32_t param_2,uint32_t param_3,uint8_t param_4);
void usb_device_task_msc_tx(cls_105b7f68 *param_1,uint32_t param_2,uint32_t param_3,uint8_t param_4);
void usb_device_task_sig_001000(cls_105b7f68 *param_1);
void usb_device_task_sig_002000(cls_105b7f68 *param_1);
void usb_device_task_ptp_rx(cls_105b7f68 *param_1, uint32_t, uint32_t);
void usb_device_task_ptp_tx(cls_105b7f68 *param_1, uint32_t, uint32_t);
void usb_device_task_sig_40000000(cls_105b7f68 *param_1,uint32_t param_2);
void usb_device_task_sig_80000000(cls_105b7f68 *param_1);
void usb_device_task_set_mode_speed(cls_105b7f68 *param_1,uint32_t param_2,uint32_t param_3);
void usb_device_task_run(cls_105b7f68 *param_1, uint32_t);
uint32_t usb_device_task_stub_one(uint32_t param_x0);
uint32_t usb_device_task_dispatch_ctrl(uint32_t param_1,uint param_2);
void usb_device_task_dispatch_bus(int param_1,uint param_2);
void usb_device_task_dispatch_vbus(int param_1,uint param_2);
void usb_device_task_dispatch_pipes(int param_1,uint param_2);
void usb_device_task_dispatch_mode(int param_1,uint param_2);
void usb_device_task_set_speed(int param_1,int param_2);
void usb_device_task_reset_all(int param_1);
void usb_device_task_dispatch_cfg(int param_1,uint param_2);
void usb_device_task_abort_pipes(int param_1);

#endif /* K10D_USB_DEVICE_TASK_H */
