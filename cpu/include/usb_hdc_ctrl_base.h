#ifndef K10D_USB_HDC_CTRL_BASE_H
#define K10D_USB_HDC_CTRL_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbHdcCtrlBase {
    uint32_t base_field_00;     /* +0x00 (cls_1059e2e0 base) */
    uint32_t vtable;            /* +0x04 (0x105b73a8) */
    uint32_t vtable_irq;        /* +0x08 (0x105b73f0) */
    void *irq_next;             /* +0x0c */
    int *listener;              /* +0x10 (event listener with 16-slot vtable) */
} UsbHdcCtrlBase;

_Static_assert(sizeof(UsbHdcCtrlBase) == 0x14, "UsbHdcCtrlBase size");
_Static_assert(offsetof(UsbHdcCtrlBase, vtable) == 0x04, "UsbHdcCtrlBase.vtable");
_Static_assert(offsetof(UsbHdcCtrlBase, vtable_irq) == 0x08, "UsbHdcCtrlBase.vtable_irq");
_Static_assert(offsetof(UsbHdcCtrlBase, listener) == 0x10, "UsbHdcCtrlBase.listener");

UsbHdcCtrlBase *usb_hdc_ctrl_base_new(UsbHdcCtrlBase *self);
void usb_hdc_ctrl_base_delete(UsbHdcCtrlBase *self, uint param_2);
void usb_hdc_ctrl_base_notify_slot5(UsbHdcCtrlBase *self, int param_2);
void usb_hdc_ctrl_base_notify_slot4(UsbHdcCtrlBase *self);
void usb_hdc_ctrl_base_notify_slot2(UsbHdcCtrlBase *self, int param_2);
void usb_hdc_ctrl_base_notify_slot3(UsbHdcCtrlBase *self);
void usb_hdc_ctrl_base_notify_slot7(UsbHdcCtrlBase *self);
void usb_hdc_ctrl_base_notify_slot8(UsbHdcCtrlBase *self);
void usb_hdc_ctrl_base_notify_slot9(UsbHdcCtrlBase *self);
void usb_hdc_ctrl_base_notify_slot10(UsbHdcCtrlBase *self);
void usb_hdc_ctrl_base_notify_slot11(UsbHdcCtrlBase *self);
void usb_hdc_ctrl_base_notify_slot12(UsbHdcCtrlBase *self);
void usb_hdc_ctrl_base_notify_slot14(UsbHdcCtrlBase *self);
void usb_hdc_ctrl_base_notify_slot15(UsbHdcCtrlBase *self);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
cls_1059e2e0 * cls_105b73a8_new(cls_105b73a8 *param_1);
void cls_105b73a8_delete(cls_105b73a8 *param_1,uint param_2);
void invoke_virtual_slot_5_104acd10(void *param_1, int param_2);
void invoke_virtual_slot_three_104acd2c(int param_1);
void invoke_virtual_slot_two_104acd48(int param_1, int param_2);
void invoke_virtual_slot_two_104acd64(int param_1);
void invoke_virtual_slot_7_104acd80(void *param_1);
void invoke_virtual_slot_8_104acd9c(void *param_1);
void invoke_virtual_slot_seven_104acdb8(int param_1);
void invoke_virtual_slot_10_104acdd4(int param_1);
void invoke_virtual_slot_11_104acdf0(void *param_1);
void invoke_virtual_slot_12_104ace0c(void *param_1);
void invoke_virtual_slot_14_104ace28(int param_1);
void invoke_virtual_slot_15_104ace44(void *param_1);

#endif /* K10D_USB_HDC_CTRL_BASE_H */
