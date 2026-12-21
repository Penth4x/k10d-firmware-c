#ifndef K10D_USB_CTRL_DISPATCHER_H
#define K10D_USB_CTRL_DISPATCHER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

int * usb_ctrl_dispatcher_new(int *param_1);
void usb_ctrl_dispatcher_delete(int *param_1,uint param_2);
uint32_t usb_ctrl_dispatcher_reset(int param_1);
uint32_t usb_ctrl_dispatcher_register_req(int *param_1,uint32_t param_2,uint param_3);
uint32_t usb_ctrl_dispatcher_bind_ep0(int param_1,uint32_t param_2);
uint32_t usb_ctrl_dispatcher_handle_setup(int *param_1);
uint32_t usb_ctrl_dispatcher_on_data_done(int param_1);
int usb_ctrl_dispatcher_lookup_req(int *param_1,uint param_2,int param_3);
bool usb_ctrl_dispatcher_is_dir_in(void *param_1,byte *param_2);

#endif /* K10D_USB_CTRL_DISPATCHER_H */
