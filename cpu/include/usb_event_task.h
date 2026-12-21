#ifndef K10D_USB_EVENT_TASK_H
#define K10D_USB_EVENT_TASK_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_fsm_base.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct UsbEventTask {
    uint32_t task_base[4];  /* +0x00..+0x0f: cls_105a2c1c RTOS task base */
    uint32_t vtable;        /* +0x10: 0x105b7994 */
    uint32_t vtable_14;     /* +0x14: 0x105b7a3c (cls_1059e4e0) */
    uint32_t vtable_18;     /* +0x18: 0x105b7a64 (cls_105b827c) */
    uint32_t vtable_1c;     /* +0x1c: 0x105b7ae4 (cls_105d8ae4) */
    uint32_t active_mode;   /* +0x20: 1=MSC, 2=PTP */
    uint32_t pending_mode;  /* +0x24 */
    uint8_t connected;      /* +0x28 */
    uint8_t pad_29[3];      /* +0x29 */
    void *transport_cb;     /* +0x2c */
    void *status_cb;        /* +0x30 */
    void *evt_flag;         /* +0x34: cls_105a2af8 */
    uint8_t max_modes;      /* +0x38 */
    uint8_t pad_39[3];      /* +0x39 */
    uint32_t *mode_ids;     /* +0x3c */
    UsbFsmBase **mode_fsms; /* +0x40 */
    void **mode_hooks;      /* +0x44 */
    UsbFsmBase *active_fsm; /* +0x48 */
    void *active_hook;      /* +0x4c */
    uint32_t xfer_arg;      /* +0x50 */
    uint8_t ep_num;         /* +0x54 */
    uint8_t pad_55[3];      /* +0x55 */
    uint32_t ep_arg;        /* +0x58 */
    uint32_t *rx_buf;       /* +0x5c: 512 B */
    uint32_t rx_len;        /* +0x60 */
    uint32_t *ctrl_buf;     /* +0x64: 512 B */
    uint32_t ctrl_len;      /* +0x68 */
} UsbEventTask;

_Static_assert(sizeof(UsbEventTask) == 0x6c, "UsbEventTask size");
_Static_assert(offsetof(UsbEventTask, vtable) == 0x10, "UsbEventTask.vtable");
_Static_assert(offsetof(UsbEventTask, vtable_14) == 0x14, "UsbEventTask.vtable_14");
_Static_assert(offsetof(UsbEventTask, vtable_18) == 0x18, "UsbEventTask.vtable_18");
_Static_assert(offsetof(UsbEventTask, vtable_1c) == 0x1c, "UsbEventTask.vtable_1c");
_Static_assert(offsetof(UsbEventTask, active_mode) == 0x20, "UsbEventTask.active_mode");
_Static_assert(offsetof(UsbEventTask, connected) == 0x28, "UsbEventTask.connected");
_Static_assert(offsetof(UsbEventTask, evt_flag) == 0x34, "UsbEventTask.evt_flag");
_Static_assert(offsetof(UsbEventTask, max_modes) == 0x38, "UsbEventTask.max_modes");
_Static_assert(offsetof(UsbEventTask, active_fsm) == 0x48, "UsbEventTask.active_fsm");
_Static_assert(offsetof(UsbEventTask, ep_num) == 0x54, "UsbEventTask.ep_num");
_Static_assert(offsetof(UsbEventTask, rx_buf) == 0x5c, "UsbEventTask.rx_buf");
_Static_assert(offsetof(UsbEventTask, ctrl_len) == 0x68, "UsbEventTask.ctrl_len");

UsbEventTask *usb_event_task_new(UsbEventTask *self, uint8_t max_modes);
void usb_event_task_delete(UsbEventTask *self, uint param_2);
uint32_t usb_event_task_alloc_slots(UsbEventTask *self);
uint32_t usb_event_task_start_all(UsbEventTask *self);
void usb_event_task_teardown(UsbEventTask *self);
uint32_t usb_event_task_register_mode(UsbEventTask *self, uint32_t mode_id, UsbFsmBase *fsm, void *hook);
void usb_event_task_sig_0001(UsbEventTask *self);
void usb_event_task_sig_0002(UsbEventTask *self);
void usb_event_task_sig_0004(UsbEventTask *self, uint32_t mode);
void usb_event_task_sig_0008(UsbEventTask *self);
void usb_event_task_sig_0010(UsbEventTask *self, uint32_t arg);
void usb_event_task_sig_0020(UsbEventTask *self, uint32_t arg);
void usb_event_task_sig_0040(UsbEventTask *self);
void usb_event_task_sig_0080(UsbEventTask *self);
void usb_event_task_sig_0100(UsbEventTask *self, uint32_t *buf, uint32_t len);
void usb_event_task_sig_0200(UsbEventTask *self, uint8_t ep, uint32_t arg);
void usb_event_task_sig_0400(UsbEventTask *self, uint8_t ep, uint32_t arg);
void usb_event_task_sig_0800(UsbEventTask *self, uint32_t *buf, uint32_t len);
uint32_t usb_event_task_get_bus_state(UsbEventTask *self);
uint32_t usb_event_task_stub_zero(void);
void usb_event_task_sig_1000(UsbEventTask *self);
void usb_event_task_run(UsbEventTask *self);
bool usb_event_task_wait_flags(UsbEventTask *self, void *out_flags, int timeout);
void usb_event_task_select_mode(UsbEventTask *self, uint32_t mode);

#endif /* K10D_USB_EVENT_TASK_H */
