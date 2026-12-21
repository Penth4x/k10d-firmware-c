#ifndef K10D_USB_DESC_MGR_H
#define K10D_USB_DESC_MGR_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint8_t usb_desc_cfg_get_type(uint8_t *param_1);
uint32_t usb_desc_cfg_get_id(int param_1);
uint32_t usb_desc_mgr_get_instance(void);
uint32_t usb_desc_mgr_init(uint32_t *param_1,int param_2);
void usb_desc_mgr_teardown(uint32_t *param_1);
void usb_desc_mgr_select_speed(uint32_t *param_1,int param_2,int param_3,int param_4);
uint32_t usb_desc_mgr_build_strings(void *param_1,int param_2,int param_3,uint16_t *param_4,uint8_t *param_5, uint32_t *param_6);
uint32_t usb_desc_mgr_build_endpoints(void *param_1,uint32_t param_2,int param_3);
uint32_t usb_desc_mgr_build_interfaces(void *param_1,uint32_t param_2,int param_3);
uint32_t usb_desc_mgr_build_configs(void *param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7);
uint32_t usb_desc_mgr_build_other_speed(void *param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7);
uint32_t usb_desc_mgr_build_device_desc(void *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4, uint8_t param_5,uint32_t param_6,uint32_t param_7,uint32_t param_8, uint32_t param_9);
uint32_t usb_desc_mgr_build_dev_qual(void *param_1,int param_2,uint32_t param_3,int param_4);
void usb_desc_mgr_new(uint32_t *param_1);
void usb_desc_mgr_delete(int param_1,uint param_2);

#endif /* K10D_USB_DESC_MGR_H */
