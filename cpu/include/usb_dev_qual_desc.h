#ifndef K10D_USB_DEV_QUAL_DESC_H
#define K10D_USB_DEV_QUAL_DESC_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_desc_base.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbDevQualDesc {
    UsbDescBase base; /* +0x00..+0x0b (vtable @ +0x08 = 0x105b7e7c) */
} UsbDevQualDesc;

_Static_assert(sizeof(UsbDevQualDesc) == 0x0c, "UsbDevQualDesc size");
_Static_assert(offsetof(UsbDevQualDesc, base) == 0x00, "UsbDevQualDesc.base");

UsbDevQualDesc *usb_dev_qual_desc_new(UsbDevQualDesc *self, int speed_idx, uint32_t param_3, int cfg_list);
void usb_dev_qual_desc_delete(UsbDevQualDesc *self, uint param_2);

#endif /* K10D_USB_DEV_QUAL_DESC_H */
