#ifndef K10D_USB_HDC_CTRL_H
#define K10D_USB_HDC_CTRL_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbHdcCtrl {
    uint32_t base_field_00;     /* +0x00 (cls_1059e2e0 base) */
    uint32_t vtable;            /* +0x04 (0x105b71d4, derives cls_105b73a8) */
    uint32_t vtable_irq;        /* +0x08 (0x105b7224, secondary IRQ vtable) */
    void *irq_next;             /* +0x0c */
    void *listener;             /* +0x10 (cls_105b73a8 field3_0x10) */
    uint8_t num_ctrl_eps;       /* +0x14 (<= 2) */
    uint8_t num_data_eps;       /* +0x15 (<= 3) */
    uint8_t bus_reset_seen;     /* +0x16 */
    uint8_t connected;          /* +0x17 */
    int speed;                  /* +0x18 (0=none, 1=FS, 2=HS) */
    int **ctrl_eps;             /* +0x1c (array of num_ctrl_eps endpoint ptrs) */
    int **data_eps;             /* +0x20 (array of num_data_eps endpoint ptrs) */
    uint32_t reg_conf;          /* +0x24 (0x68000000) */
    uint32_t reg_mode;          /* +0x28 (0x68000004) */
    uint32_t reg_ints;          /* +0x2c (0x68000008) */
    uint32_t reg_epinten;       /* +0x30 (0x6800000c) */
    uint32_t reg_epints;        /* +0x34 (0x68000010) */
    uint32_t reg_f0;            /* +0x38 (0x680000f0) */
    uint32_t ep_buf_regs[5];    /* +0x3c..+0x4f (0x68000200..0x68000210) */
    uint32_t *ep_buf_table;     /* +0x50 (5-word heap table of ep_buf_regs) */
} UsbHdcCtrl;

_Static_assert(sizeof(UsbHdcCtrl) == 0x54, "UsbHdcCtrl size");
_Static_assert(offsetof(UsbHdcCtrl, vtable) == 0x04, "UsbHdcCtrl.vtable");
_Static_assert(offsetof(UsbHdcCtrl, vtable_irq) == 0x08, "UsbHdcCtrl.vtable_irq");
_Static_assert(offsetof(UsbHdcCtrl, num_ctrl_eps) == 0x14, "UsbHdcCtrl.num_ctrl_eps");
_Static_assert(offsetof(UsbHdcCtrl, speed) == 0x18, "UsbHdcCtrl.speed");
_Static_assert(offsetof(UsbHdcCtrl, ctrl_eps) == 0x1c, "UsbHdcCtrl.ctrl_eps");
_Static_assert(offsetof(UsbHdcCtrl, reg_conf) == 0x24, "UsbHdcCtrl.reg_conf");
_Static_assert(offsetof(UsbHdcCtrl, ep_buf_regs) == 0x3c, "UsbHdcCtrl.ep_buf_regs");
_Static_assert(offsetof(UsbHdcCtrl, ep_buf_table) == 0x50, "UsbHdcCtrl.ep_buf_table");

UsbHdcCtrl *usb_hdc_ctrl_new(UsbHdcCtrl *self, uint8_t param_2, uint8_t param_3);
void usb_hdc_ctrl_delete(UsbHdcCtrl *self, uint param_2);
uint32_t usb_hdc_ctrl_alloc_ep_arrays(UsbHdcCtrl *self);
uint32_t usb_hdc_ctrl_enable_irqs(UsbHdcCtrl *self);
void usb_hdc_ctrl_free_ep_arrays(UsbHdcCtrl *self);
void usb_hdc_ctrl_on_irq(UsbHdcCtrl *self);
uint8_t usb_hdc_ctrl_connect(UsbHdcCtrl *self, int param_2);
uint32_t usb_hdc_ctrl_disconnect(UsbHdcCtrl *self);
uint8_t usb_hdc_ctrl_is_connected(UsbHdcCtrl *self);
uint32_t usb_hdc_ctrl_get_speed(UsbHdcCtrl *self);
uint32_t usb_hdc_ctrl_poll_reg_bits(UsbHdcCtrl *self, uint *param_2, uint param_3, uint param_4, uint param_5);
uint32_t usb_hdc_ctrl_handle_bus_irq(UsbHdcCtrl *self);
uint32_t usb_hdc_ctrl_handle_ep_irqs(UsbHdcCtrl *self);
uint32_t usb_hdc_ctrl_apply_speed_and_unmask(UsbHdcCtrl *self, int param_2);
void usb_hdc_ctrl_set_speed(UsbHdcCtrl *self, int param_2);
void usb_hdc_ctrl_notify_eps_speed(UsbHdcCtrl *self, uint32_t param_2);

#endif /* K10D_USB_HDC_CTRL_H */
