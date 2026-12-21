#ifndef K10D_USB_DEV_QUAL_DESC_H
#define K10D_USB_DEV_QUAL_DESC_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

int usb_dev_qual_desc_new(cls_105b7e7c *param_1,int param_2,uint32_t param_3,int param_4);
void usb_dev_qual_desc_delete(cls_105b7e7c *param_1,uint param_2);

#endif /* K10D_USB_DEV_QUAL_DESC_H */
