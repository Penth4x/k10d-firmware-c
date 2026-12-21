#ifndef K10D_USB_DEVICE_FACADE_H
#define K10D_USB_DEVICE_FACADE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint32_t usb_device_facade_get_instance(void);
uint32_t usb_device_facade_init(uint32_t param_1,uint32_t param_2);
uint32_t usb_device_facade_start(uint32_t param_1,uint32_t param_2);
void usb_device_facade_teardown(uint32_t param_x0);
void usb_device_facade_diag_stack(void);
uint32_t usb_device_facade_get_hdc_iface(void);
void usb_device_facade_set_ep_cb(uint32_t param_1,uint32_t param_2);
void usb_device_facade_on_vbus(uint32_t param_1,uint32_t param_2);
void usb_device_facade_set_max_lun(uint32_t param_1,uint32_t param_2);
void usb_device_facade_new(int param_1);
void usb_device_facade_delete(int param_1,uint param_2);

#endif /* K10D_USB_DEVICE_FACADE_H */
