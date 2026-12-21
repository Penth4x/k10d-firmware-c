#ifndef K10D_USB_HDC_MGR_H
#define K10D_USB_HDC_MGR_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

void * usb_hdc_mgr_get_instance(void);
uint32_t usb_hdc_mgr_init(byte *param_1);
uint32_t usb_hdc_mgr_enable_all(void *param_1);
void usb_hdc_mgr_teardown(int param_1);
uint32_t usb_hdc_mgr_get_ctrl(int param_1);
void usb_hdc_mgr_delete_reg_array_a(uint32_t param_1,int param_2,uint param_3);
void usb_hdc_mgr_delete_reg_array_b(uint32_t param_1,int param_2,uint param_3);
void usb_hdc_mgr_new(uint8_t *param_1);
void usb_hdc_mgr_delete(int param_1,uint param_2);

#endif /* K10D_USB_HDC_MGR_H */
