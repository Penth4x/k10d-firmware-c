#ifndef K10D_USB_DEVICE_MGR_H
#define K10D_USB_DEVICE_MGR_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint32_t usb_device_mgr_get_instance(void);
uint32_t usb_device_mgr_init(int *param_1,uint32_t param_2);
void usb_device_mgr_start(int *param_1, uint32_t param_x1);
void usb_device_mgr_teardown(int *param_1);
void usb_device_mgr_diag_stack(int param_1);
void usb_device_mgr_set_ep_cb(int param_1,uint32_t param_2);
void usb_device_mgr_on_vbus(int param_1, uint32_t param_x1);
int usb_device_mgr_get_hdc_iface(int param_1);
void usb_device_mgr_set_max_lun(int param_1,char param_2);
int usb_device_mgr_build_ep_array(void *param_1,uint32_t param_2,void *param_3,int param_4);
int usb_device_mgr_build_ctrl_pipes(void *param_1,ushort param_2,uint16_t param_3);
int usb_device_mgr_build_ep0_handlers(void *param_1,ushort param_2,int param_3,int param_4);
int usb_device_mgr_build_get_desc_req(int param_1,uint32_t param_2,uint32_t param_3);
int usb_device_mgr_build_std_reqs(void *param_1,byte *param_2);
uint32_t * usb_device_mgr_build_class_reqs(int *param_1, uint32_t param_x1);
uint32_t usb_device_mgr_register_all_reqs(int param_1,int param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5);
void usb_device_mgr_new(uint32_t *param_1);
void usb_device_mgr_delete(int param_1,uint param_2);

#endif /* K10D_USB_DEVICE_MGR_H */
