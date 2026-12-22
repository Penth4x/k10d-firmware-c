#ifndef K10D_USB_EP_STATUS_REG_H
#define K10D_USB_EP_STATUS_REG_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbEpStatusReg {
    cls_105b7448 base;          /* +0x00..+0x13 (vtable@0x10=0x105b719c) */
    uint32_t status_masks[12];  /* +0x14..+0x43 */
    uint32_t combined_mask;     /* +0x44 */
} UsbEpStatusReg;

_Static_assert(sizeof(UsbEpStatusReg) == 0x48, "UsbEpStatusReg size");
_Static_assert(offsetof(UsbEpStatusReg, base.field_0x10) == 0x10, "UsbEpStatusReg.vtable");
_Static_assert(offsetof(UsbEpStatusReg, status_masks) == 0x14, "UsbEpStatusReg.status_masks");
_Static_assert(offsetof(UsbEpStatusReg, combined_mask) == 0x44, "UsbEpStatusReg.combined_mask");

UsbEpStatusReg *usb_ep_status_reg_new(UsbEpStatusReg *self, int param_2);
void usb_ep_status_reg_delete(UsbEpStatusReg *self, uint param_2);
uint32_t usb_ep_status_reg_init_table(uint32_t param_1);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
cls_105b719c * cls_105b719c_new(cls_105b719c *param_1,int param_2);
void cls_105b719c_delete(cls_105b719c *param_1,uint param_2);
uint32_t copy_rodata_block_to_sram(uint32_t param_1);

#endif /* K10D_USB_EP_STATUS_REG_H */
