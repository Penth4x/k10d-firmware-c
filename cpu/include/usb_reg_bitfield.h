#ifndef K10D_USB_REG_BITFIELD_H
#define K10D_USB_REG_BITFIELD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

void usb_reg_bitfield_write_masked(uint32_t *param_1,uint param_2,uint param_3);
void usb_reg_bitfield_new(cls_105b7448 *param_1,void *param_2,uint32_t param_3,uint32_t param_4, uint32_t param_5);
void usb_reg_bitfield_delete(cls_105b7448 *param_1,uint param_2);

#endif /* K10D_USB_REG_BITFIELD_H */
