#ifndef K10D_USB_TASK_MGR_H
#define K10D_USB_TASK_MGR_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint32_t usb_task_mgr_get_instance(void);
void usb_task_mgr_init(int *param_1,uint32_t param_2);
void usb_task_mgr_start(int *param_1, uint32_t param_x1);
void usb_task_mgr_teardown(int *param_1);
void usb_task_mgr_diag_stack(uint32_t *param_1);
void usb_task_mgr_set_callback(int *param_1,uint32_t param_2);
void usb_task_mgr_set_transport(int *param_1,uint32_t param_2);
int usb_task_mgr_get_ep_iface(int *param_1);
int usb_task_mgr_get_vendor_iface(int param_1);
void usb_task_mgr_init_luns(uint32_t param_1,void *param_2,void *param_3,int param_4);
void usb_task_mgr_new(uint32_t *param_1);
void usb_task_mgr_delete(int param_1,uint param_2);
void usb_task_mgr_init_vendor_ctx(void *param_1);

#endif /* K10D_USB_TASK_MGR_H */
