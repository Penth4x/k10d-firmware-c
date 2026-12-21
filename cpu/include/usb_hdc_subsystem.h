#ifndef K10D_USB_HDC_SUBSYSTEM_H
#define K10D_USB_HDC_SUBSYSTEM_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

void * usb_hdc_subsystem_get_instance(void);
uint32_t usb_hdc_subsystem_init(cls_105b7418 *param_1);
uint32_t usb_hdc_subsystem_start(cls_105b7418 *param_1);
void usb_hdc_subsystem_stop(cls_105b7418 *param_1);
cls_1059e380 * usb_hdc_subsystem_new(cls_105b7418 *param_1);
void usb_hdc_subsystem_delete(cls_105b7418 *param_1,uint param_2);

#endif /* K10D_USB_HDC_SUBSYSTEM_H */
