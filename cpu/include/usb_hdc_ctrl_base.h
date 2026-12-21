#ifndef K10D_USB_HDC_CTRL_BASE_H
#define K10D_USB_HDC_CTRL_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_1059e2e0 * usb_hdc_ctrl_base_new(cls_105b73a8 *param_1);
void usb_hdc_ctrl_base_delete(cls_105b73a8 *param_1,uint param_2);
void usb_hdc_ctrl_base_notify_slot5(void *param_1, int param_2);
void usb_hdc_ctrl_base_notify_slot4(int param_1);
void usb_hdc_ctrl_base_notify_slot2(int param_1, int param_2);
void usb_hdc_ctrl_base_notify_slot3(int param_1);
void usb_hdc_ctrl_base_notify_slot7(void *param_1);
void usb_hdc_ctrl_base_notify_slot8(void *param_1);
void usb_hdc_ctrl_base_notify_slot9(int param_1);
void usb_hdc_ctrl_base_notify_slot10(int param_1);
void usb_hdc_ctrl_base_notify_slot11(void *param_1);
void usb_hdc_ctrl_base_notify_slot12(void *param_1);
void usb_hdc_ctrl_base_notify_slot14(int param_1);
void usb_hdc_ctrl_base_notify_slot15(void *param_1);

#endif /* K10D_USB_HDC_CTRL_BASE_H */
