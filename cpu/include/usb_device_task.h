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


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
uint32_t * cls_105b7f68_new(uint32_t *param_1);
void cls_105b7f68_delete(cls_105b7f68 *param_1,uint param_2);
bool allocate_and_init_subobject_104b333a(cls_105b7f68 *param_1);
uint32_t check_and_invoke_subobject(cls_105b7f68 *param_1);
void release_object_at_offset_0x44(cls_105b7f68 *param_1);
void store_value_and_set_flag_104b33fe(cls_105b7f68 *param_1,uint32_t param_2);
void set_flag_on_nested_object_104b3418(cls_105b7f68 *param_1);
void set_flag_on_nested_object_104b342e(cls_105b7f68 *param_1);
void store_value_and_set_flag_104b3446(cls_105b7f68 *param_1,uint32_t param_2);
void call_helper_and_set_flag_104b3462(cls_105b7f68 *param_1);
void set_flag_on_nested_object_104b3482(cls_105b7f68 *param_1);
void set_flag_on_nested_object_104b3496(cls_105b7f68 *param_1);
void set_flag_on_nested_object_104b34aa(cls_105b7f68 *param_1);
void set_flag_on_nested_object_104b34be(cls_105b7f68 *param_1);
void set_flag_on_nested_object_104b34d2(cls_105b7f68 *param_1);
void set_flag_on_nested_object_104b34e6(cls_105b7f68 *param_1);
bool call_subobject_if_flag_set(cls_105b7f68 *param_1,uint32_t *param_2,uint32_t param_3);
void set_flag_on_nested_object_104b352e(cls_105b7f68 *param_1);
void set_flag_on_nested_object_104b3542(cls_105b7f68 *param_1);
bool call_subobject_then_set_flag(cls_105b7f68 *param_1,uint32_t *param_2,uint32_t param_3);
void call_two_object_helpers_104b35ae(cls_105b7f68 *param_1,uint32_t param_2,uint32_t param_3,uint8_t param_4);
void release_and_set_flag_on_object_104b35d6(cls_105b7f68 *param_1,uint32_t param_2,uint32_t param_3,uint8_t param_4);
void set_flag_on_object_field_104b35fe(cls_105b7f68 *param_1);
void set_flag_on_object_field_104b3614(cls_105b7f68 *param_1);
void call_two_object_helpers_104b362a(cls_105b7f68 *param_1, uint32_t, uint32_t);
void release_and_set_flag_on_object_104b3652(cls_105b7f68 *param_1, uint32_t, uint32_t);
void store_value_and_set_flag_104b367a(cls_105b7f68 *param_1,uint32_t param_2);
void set_flag_on_object_field_104b3696(cls_105b7f68 *param_1);
void store_two_values_and_set_flag_104b36ae(cls_105b7f68 *param_1,uint32_t param_2,uint32_t param_3);
void poll_and_process_queue_items(cls_105b7f68 *param_1, uint32_t);
uint32_t return_one(uint32_t param_x0);
uint32_t dispatch_flagged_subtasks(uint32_t param_1,uint param_2);
void dispatch_bitmask_operations(int param_1,uint param_2);
void dispatch_object_flags(int param_1,uint param_2);
void dispatch_subsystem_init_flags(int param_1,uint param_2);
void dispatch_two_virtual_flags_104b3a5e(int param_1,uint param_2);
void update_object_state_and_dispatch_104b3ade(int param_1,int param_2);
void invoke_virtual_slot_and_clear_flags(int param_1);
void dispatch_event_flag_0x20000000(int param_1,uint param_2);
void invoke_virtual_slot_two_on_two_objects_104b3bca(int param_1);

#endif /* K10D_USB_DEVICE_TASK_H */
