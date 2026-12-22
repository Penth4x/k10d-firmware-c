#ifndef K10D_USB_EP_PIPE_BASE_H
#define K10D_USB_EP_PIPE_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbEpPipeBase {
    uint32_t vtable; /* +0x00: 0x105b7f08 */
} UsbEpPipeBase;

_Static_assert(sizeof(UsbEpPipeBase) == 0x04, "UsbEpPipeBase size");
_Static_assert(offsetof(UsbEpPipeBase, vtable) == 0x00, "UsbEpPipeBase.vtable");

void usb_ep_pipe_base_new(UsbEpPipeBase *self);
void usb_ep_pipe_base_delete(UsbEpPipeBase *self, uint param_2);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
void cls_105b7f08_new(cls_105b7f08 *param_1);
void cls_105b7f08_delete(uint32_t *param_1,uint param_2);

#endif /* K10D_USB_EP_PIPE_BASE_H */
