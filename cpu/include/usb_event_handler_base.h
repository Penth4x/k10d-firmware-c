#ifndef K10D_USB_EVENT_HANDLER_BASE_H
#define K10D_USB_EVENT_HANDLER_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

void usb_event_handler_base_new(cls_105b7d6c *param_1);
void usb_event_handler_base_delete(uint32_t *param_1,uint param_2);
uint32_t usb_event_handler_base_default_ok(void);

#endif /* K10D_USB_EVENT_HANDLER_BASE_H */
