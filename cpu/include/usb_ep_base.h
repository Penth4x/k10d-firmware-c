#ifndef K10D_USB_EP_BASE_H
#define K10D_USB_EP_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbEpBase {
    uint32_t vtable;            /* +0x00 (0x105b74d8) */
} UsbEpBase;

_Static_assert(sizeof(UsbEpBase) == 0x04, "UsbEpBase size");

void usb_ep_base_new(UsbEpBase *self);
void usb_ep_base_delete(UsbEpBase *self, uint param_2);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
void cls_105b74d8_new(cls_105b74d8 *param_1);
void cls_105b74d8_delete(uint32_t *param_1,uint param_2);

#endif /* K10D_USB_EP_BASE_H */
