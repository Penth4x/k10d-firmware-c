#ifndef K10D_USB_EP_CTRL_REG_H
#define K10D_USB_EP_CTRL_REG_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbEpCtrlReg {
    cls_105b7448 base;          /* +0x00..+0x13 (reg@0, init@4, mask_a@8, mask_b@c, vtable@0x10=0x105b703c) */
    uint32_t bitmasks[17];      /* +0x14..+0x57 */
    uint32_t combined_mask;     /* +0x58 */
} UsbEpCtrlReg;

_Static_assert(sizeof(UsbEpCtrlReg) == 0x5c, "UsbEpCtrlReg size");
_Static_assert(offsetof(UsbEpCtrlReg, base.field_0x10) == 0x10, "UsbEpCtrlReg.vtable");
_Static_assert(offsetof(UsbEpCtrlReg, bitmasks) == 0x14, "UsbEpCtrlReg.bitmasks");
_Static_assert(offsetof(UsbEpCtrlReg, combined_mask) == 0x58, "UsbEpCtrlReg.combined_mask");

UsbEpCtrlReg *usb_ep_ctrl_reg_new(UsbEpCtrlReg *self, int param_2);
void usb_ep_ctrl_reg_delete(UsbEpCtrlReg *self, uint param_2);
void usb_ep_ctrl_reg_apply_default(UsbEpCtrlReg *self);
uint32_t usb_ep_ctrl_reg_init_table(uint32_t param_1);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
cls_105b703c * cls_105b703c_new(cls_105b703c *param_1,int param_2);
void cls_105b703c_delete(cls_105b703c *param_1,uint param_2);
void call_helper_with_param_and_field5(uint32_t *param_1);
uint32_t initialize_sram_pointer_block(uint32_t param_1);

#endif /* K10D_USB_EP_CTRL_REG_H */
