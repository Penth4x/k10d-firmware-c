#ifndef K10D_USB_PIPE_PAIR_BASE_H
#define K10D_USB_PIPE_PAIR_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbPipePairBase {
    uint32_t vtable;              /* +0x00: 0x105b81b0 */
} UsbPipePairBase;

_Static_assert(sizeof(UsbPipePairBase) == 0x04, "UsbPipePairBase size");
_Static_assert(offsetof(UsbPipePairBase, vtable) == 0x00, "UsbPipePairBase.vtable");

void usb_pipe_pair_base_new(UsbPipePairBase *self);
void usb_pipe_pair_base_delete(UsbPipePairBase *self, uint param_2);

#endif /* K10D_USB_PIPE_PAIR_BASE_H */
