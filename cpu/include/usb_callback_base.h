#ifndef K10D_USB_CALLBACK_BASE_H
#define K10D_USB_CALLBACK_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbCallbackBase {
    uint32_t vtable;              /* +0x00: 0x105b8234 */
} UsbCallbackBase;

_Static_assert(sizeof(UsbCallbackBase) == 0x04, "UsbCallbackBase size");
_Static_assert(offsetof(UsbCallbackBase, vtable) == 0x00, "UsbCallbackBase.vtable");

void usb_callback_base_new(UsbCallbackBase *self);
void usb_callback_base_delete(UsbCallbackBase *self, uint param_2);

#endif /* K10D_USB_CALLBACK_BASE_H */
