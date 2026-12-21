#ifndef K10D_USB_MSC_SESSION_H
#define K10D_USB_MSC_SESSION_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint32_t usb_msc_session_get_instance(void);
void usb_msc_session_init(int *param_1,uint32_t param_2);
void usb_msc_session_start(uint32_t *param_1);
void usb_msc_session_teardown(int *param_1);
void usb_msc_session_set_transport(void *param_1,uint32_t param_2);
void usb_msc_session_init_luns(int param_1,int param_2,int param_3,int param_4);
void usb_msc_session_set_ext_arg(uint32_t param_1,uint32_t param_2);
void usb_msc_session_new(uint32_t *param_1);
void usb_msc_session_delete(int param_1,uint param_2);

#endif /* K10D_USB_MSC_SESSION_H */
