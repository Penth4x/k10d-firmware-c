#ifndef K10D_USB_PIPE_BASE_H
#define K10D_USB_PIPE_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbPipeBase {
    uint32_t vtable; /* +0x00: 0x105b7ee0 */
} UsbPipeBase;

_Static_assert(sizeof(UsbPipeBase) == 0x04, "UsbPipeBase size");
_Static_assert(offsetof(UsbPipeBase, vtable) == 0x00, "UsbPipeBase.vtable");

void usb_pipe_base_new(UsbPipeBase *self);
void usb_pipe_base_delete(UsbPipeBase *self, uint param_2);

#endif /* K10D_USB_PIPE_BASE_H */
