#ifndef K10D_USB_EP_CMD_REG_H
#define K10D_USB_EP_CMD_REG_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbEpCmdReg {
    cls_105b7448 base;          /* +0x00..+0x13 (vtable@0x10=0x105b709c) */
    uint32_t cmd_masks[3];      /* +0x14..+0x1f */
} UsbEpCmdReg;

_Static_assert(sizeof(UsbEpCmdReg) == 0x20, "UsbEpCmdReg size");
_Static_assert(offsetof(UsbEpCmdReg, base.field_0x10) == 0x10, "UsbEpCmdReg.vtable");
_Static_assert(offsetof(UsbEpCmdReg, cmd_masks) == 0x14, "UsbEpCmdReg.cmd_masks");

UsbEpCmdReg *usb_ep_cmd_reg_new(UsbEpCmdReg *self, int param_2);
void usb_ep_cmd_reg_delete(UsbEpCmdReg *self, uint param_2);
uint32_t usb_ep_cmd_reg_init_table(uint32_t param_1);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
cls_105b709c * cls_105b709c_new(cls_105b709c *param_1,int param_2);
void cls_105b709c_delete(cls_105b709c *param_1,uint param_2);
uint32_t copy_rodata_to_sram_104aabfe(uint32_t param_1);

#endif /* K10D_USB_EP_CMD_REG_H */
