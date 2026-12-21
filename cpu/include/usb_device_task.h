#ifndef K10D_USB_DEVICE_TASK_H
#define K10D_USB_DEVICE_TASK_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_ep0_pipe.h"
#include "usb_msc_data_pipe.h"
#include "usb_ptp_data_pipe.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct UsbDeviceTask {
    uint32_t vtable;              /* +0x00: 0x105b7f68 (cls_1059e4e0) */
    uint32_t task_base[4];        /* +0x04..+0x13: cls_105a2c1c RTOS task base */
    uint32_t vtable_14;           /* +0x14: 0x105b8068 */
    uint32_t vtable_18;           /* +0x18: 0x105b8080 (ScsiHandlerBase) */
    uint32_t vtable_1c;           /* +0x1c: 0x105b8108 (cls_105b82fc) */
    uint8_t bus_state;            /* +0x20: 0xff initial */
    uint8_t pad_21[3];            /* +0x21 */
    void *hdc_ctrl;               /* +0x24: UsbHdcCtrl* */
    UsbEp0Pipe *ep0_pipe;         /* +0x28 */
    UsbMscDataPipe *msc_pipe;     /* +0x2c */
    UsbPtpDataPipe *ptp_pipe;     /* +0x30 */
    void *mode_ring;              /* +0x34 */
    uint32_t cur_mode;            /* +0x38 */
    uint32_t pending_speed;       /* +0x3c */
    uint32_t cur_speed;           /* +0x40 */
    void *evt_flag;               /* +0x44: cls_105a2af8 */
    void *event_cb;               /* +0x48: UsbEventTask ep_iface */
} UsbDeviceTask;

_Static_assert(sizeof(UsbDeviceTask) == 0x4c, "UsbDeviceTask size");
_Static_assert(offsetof(UsbDeviceTask, vtable) == 0x00, "UsbDeviceTask.vtable");
_Static_assert(offsetof(UsbDeviceTask, task_base) == 0x04, "UsbDeviceTask.task_base");
_Static_assert(offsetof(UsbDeviceTask, vtable_14) == 0x14, "UsbDeviceTask.vtable_14");
_Static_assert(offsetof(UsbDeviceTask, vtable_18) == 0x18, "UsbDeviceTask.vtable_18");
_Static_assert(offsetof(UsbDeviceTask, vtable_1c) == 0x1c, "UsbDeviceTask.vtable_1c");
_Static_assert(offsetof(UsbDeviceTask, bus_state) == 0x20, "UsbDeviceTask.bus_state");
_Static_assert(offsetof(UsbDeviceTask, hdc_ctrl) == 0x24, "UsbDeviceTask.hdc_ctrl");
_Static_assert(offsetof(UsbDeviceTask, ep0_pipe) == 0x28, "UsbDeviceTask.ep0_pipe");
_Static_assert(offsetof(UsbDeviceTask, msc_pipe) == 0x2c, "UsbDeviceTask.msc_pipe");
_Static_assert(offsetof(UsbDeviceTask, ptp_pipe) == 0x30, "UsbDeviceTask.ptp_pipe");
_Static_assert(offsetof(UsbDeviceTask, mode_ring) == 0x34, "UsbDeviceTask.mode_ring");
_Static_assert(offsetof(UsbDeviceTask, cur_mode) == 0x38, "UsbDeviceTask.cur_mode");
_Static_assert(offsetof(UsbDeviceTask, pending_speed) == 0x3c, "UsbDeviceTask.pending_speed");
_Static_assert(offsetof(UsbDeviceTask, cur_speed) == 0x40, "UsbDeviceTask.cur_speed");
_Static_assert(offsetof(UsbDeviceTask, evt_flag) == 0x44, "UsbDeviceTask.evt_flag");
_Static_assert(offsetof(UsbDeviceTask, event_cb) == 0x48, "UsbDeviceTask.event_cb");

UsbDeviceTask *usb_device_task_new(UsbDeviceTask *self);
void usb_device_task_delete(UsbDeviceTask *self, uint param_2);
bool usb_device_task_alloc(UsbDeviceTask *self);
uint32_t usb_device_task_start(UsbDeviceTask *self);
void usb_device_task_teardown(UsbDeviceTask *self);
void usb_device_task_sig_040000(UsbDeviceTask *self, uint32_t speed);
void usb_device_task_sig_080000(UsbDeviceTask *self);
void usb_device_task_sig_100000(UsbDeviceTask *self);
void usb_device_task_sig_200000(UsbDeviceTask *self, uint32_t arg);
void usb_device_task_sig_400000(UsbDeviceTask *self);
void usb_device_task_sig_000001(UsbDeviceTask *self);
void usb_device_task_sig_000002(UsbDeviceTask *self);
void usb_device_task_sig_000004(UsbDeviceTask *self);
void usb_device_task_sig_000008(UsbDeviceTask *self);
void usb_device_task_sig_000010(UsbDeviceTask *self);
void usb_device_task_sig_000020(UsbDeviceTask *self);
bool usb_device_task_msc_stage_ctrl(UsbDeviceTask *self, uint32_t *buf, uint32_t len);
void usb_device_task_sig_000080(UsbDeviceTask *self);
void usb_device_task_sig_000100(UsbDeviceTask *self);
bool usb_device_task_ptp_stage_ctrl(UsbDeviceTask *self, uint32_t *buf, uint32_t len);
bool usb_device_task_set_hdc(UsbDeviceTask *self, void *event_cb);
uint32_t usb_device_task_set_desc_mgr(UsbDeviceTask *self, void *hdc_ctrl);
void usb_device_task_msc_rx(UsbDeviceTask *self, uint32_t buf, uint32_t len, uint8_t flags);
void usb_device_task_msc_tx(UsbDeviceTask *self, uint32_t buf, uint32_t len, uint8_t flags);
void usb_device_task_sig_001000(UsbDeviceTask *self);
void usb_device_task_sig_002000(UsbDeviceTask *self);
void usb_device_task_ptp_rx(UsbDeviceTask *self, uint32_t buf, uint32_t len);
void usb_device_task_ptp_tx(UsbDeviceTask *self, uint32_t buf, uint32_t len);
void usb_device_task_sig_40000000(UsbDeviceTask *self, uint32_t speed);
void usb_device_task_sig_80000000(UsbDeviceTask *self);
void usb_device_task_set_mode_speed(UsbDeviceTask *self, uint32_t mode, uint32_t speed);
void usb_device_task_run(UsbDeviceTask *self, uint32_t param_2);
uint32_t usb_device_task_stub_one(UsbDeviceTask *self);
uint32_t usb_device_task_dispatch_ctrl(UsbDeviceTask *self, uint flags);
void usb_device_task_dispatch_bus(UsbDeviceTask *self, uint flags);
void usb_device_task_dispatch_vbus(UsbDeviceTask *self, uint flags);
void usb_device_task_dispatch_pipes(UsbDeviceTask *self, uint flags);
void usb_device_task_dispatch_mode(UsbDeviceTask *self, uint flags);
void usb_device_task_set_speed(UsbDeviceTask *self, int speed);
void usb_device_task_reset_all(UsbDeviceTask *self);
void usb_device_task_dispatch_cfg(UsbDeviceTask *self, uint flags);
void usb_device_task_abort_pipes(UsbDeviceTask *self);

#endif /* K10D_USB_DEVICE_TASK_H */
