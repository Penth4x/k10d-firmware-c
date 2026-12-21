#ifndef K10D_USB_DEVICE_CB_BASE_H
#define K10D_USB_DEVICE_CB_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

void usb_device_cb_base_new(cls_105b82fc *param_1);
void usb_device_cb_base_delete(cls_105b82fc *param_1,uint param_2);
uint32_t usb_device_cb_base_default_zero(void);
uint32_t usb_device_cb_base_noop_1(uint32_t param_1);
uint32_t usb_device_cb_base_noop_2(uint32_t param_1);
uint32_t usb_device_cb_base_noop_3(uint32_t param_1);
uint32_t usb_device_cb_base_noop_4(uint32_t param_1);
uint32_t usb_device_cb_base_noop_5(uint32_t param_1);

#endif /* K10D_USB_DEVICE_CB_BASE_H */
