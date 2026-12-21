#ifndef K10D_USB_SUBSYSTEM_H
#define K10D_USB_SUBSYSTEM_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

cls_1059e380 * usb_subsystem_new(cls_105b8204 *param_1);
void usb_subsystem_delete(cls_105b8204 *param_1,uint param_2);
uint32_t usb_subsystem_get_instance(void);
uint32_t usb_subsystem_init(cls_105b8204 *param_1);
uint32_t usb_subsystem_start(uint32_t param_1,uint32_t param_2);
void usb_subsystem_teardown(void);
void usb_subsystem_diag_stack(void);
uint32_t usb_subsystem_get_hdc_iface(void);
uint32_t usb_subsystem_get_ep_iface(void);
uint32_t usb_subsystem_get_vendor_iface(void);
void usb_subsystem_on_vbus(uint32_t param_1,uint32_t param_2);
void usb_subsystem_bind_dev_to_task(uint32_t param_1,uint32_t param_2,uint32_t param_3);
void usb_subsystem_bind_task_to_dev(uint32_t param_1,uint32_t param_2,uint32_t param_3);
void usb_subsystem_attach_luns(uint32_t param_1,uint32_t param_2,uint32_t param_3);

#endif /* K10D_USB_SUBSYSTEM_H */
