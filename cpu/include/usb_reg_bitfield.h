#ifndef K10D_USB_REG_BITFIELD_H
#define K10D_USB_REG_BITFIELD_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbRegBitfield {
    uint32_t reg_addr;          /* +0x00 (MMIO register pointer) */
    uint32_t reset_val;         /* +0x04 (default/reset value) */
    uint32_t set_mask;          /* +0x08 (sticky OR mask) */
    uint32_t keep_mask;         /* +0x0c (read-preserve AND mask) */
    uint32_t vtable;            /* +0x10 (0x105b7448) */
} UsbRegBitfield;

_Static_assert(sizeof(UsbRegBitfield) == 0x14, "UsbRegBitfield size");
_Static_assert(offsetof(UsbRegBitfield, reset_val) == 0x04, "UsbRegBitfield.reset_val");
_Static_assert(offsetof(UsbRegBitfield, vtable) == 0x10, "UsbRegBitfield.vtable");

void usb_reg_bitfield_write_masked(UsbRegBitfield *self, uint param_2, uint param_3);
void usb_reg_bitfield_new(UsbRegBitfield *self, void *param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5);
void usb_reg_bitfield_delete(UsbRegBitfield *self, uint param_2);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
void merge_masked_word_fields(uint32_t *param_1,uint param_2,uint param_3);
void cls_105b7448_new(cls_105b7448 *param_1,void *param_2,uint32_t param_3,uint32_t param_4,
                     uint32_t param_5);
void cls_105b7448_delete(cls_105b7448 *param_1,uint param_2);

#endif /* K10D_USB_REG_BITFIELD_H */
