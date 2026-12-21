#ifndef K10D_USB_EVENT_HANDLER_BASE_H
#define K10D_USB_EVENT_HANDLER_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbEventHandlerBase {
    uint32_t vtable; /* +0x00: 0x105b7d6c */
} UsbEventHandlerBase;

_Static_assert(sizeof(UsbEventHandlerBase) == 0x04, "UsbEventHandlerBase size");
_Static_assert(offsetof(UsbEventHandlerBase, vtable) == 0x00, "UsbEventHandlerBase.vtable");

void usb_event_handler_base_new(UsbEventHandlerBase *self);
void usb_event_handler_base_delete(UsbEventHandlerBase *self, uint param_2);
uint32_t usb_event_handler_base_default_ok(void);

#endif /* K10D_USB_EVENT_HANDLER_BASE_H */
