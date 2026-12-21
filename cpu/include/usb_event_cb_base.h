#ifndef K10D_USB_EVENT_CB_BASE_H
#define K10D_USB_EVENT_CB_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbEventCbBase {
    uint32_t vtable;              /* +0x00: 0x105b827c */
} UsbEventCbBase;

_Static_assert(sizeof(UsbEventCbBase) == 0x04, "UsbEventCbBase size");
_Static_assert(offsetof(UsbEventCbBase, vtable) == 0x00, "UsbEventCbBase.vtable");

void usb_event_cb_base_new(UsbEventCbBase *self);
void usb_event_cb_base_delete(UsbEventCbBase *self, uint param_2);

#endif /* K10D_USB_EVENT_CB_BASE_H */
