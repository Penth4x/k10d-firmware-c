#ifndef K10D_USB_TASK_MGR_H
#define K10D_USB_TASK_MGR_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "settings_snapshot.h"
#include "usb_event_task.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbTaskMgr {
    UsbEventTask *event_task;         /* +0x00 */
    SettingsSnapshot *settings_snap;  /* +0x04 */
    void *vendor_cmd_ctx;             /* +0x08: cls_105d8b38 */
} UsbTaskMgr;

_Static_assert(sizeof(UsbTaskMgr) == 0x0c, "UsbTaskMgr size");
_Static_assert(offsetof(UsbTaskMgr, event_task) == 0x00, "UsbTaskMgr.event_task");
_Static_assert(offsetof(UsbTaskMgr, settings_snap) == 0x04, "UsbTaskMgr.settings_snap");
_Static_assert(offsetof(UsbTaskMgr, vendor_cmd_ctx) == 0x08, "UsbTaskMgr.vendor_cmd_ctx");

UsbTaskMgr *usb_task_mgr_get_instance(void);
void usb_task_mgr_init(UsbTaskMgr *self, uint32_t cfg);
void usb_task_mgr_start(UsbTaskMgr *self, uint32_t param_x1);
void usb_task_mgr_teardown(UsbTaskMgr *self);
void usb_task_mgr_diag_stack(UsbTaskMgr *self);
void usb_task_mgr_set_callback(UsbTaskMgr *self, void *cb);
void usb_task_mgr_set_transport(UsbTaskMgr *self, void *transport);
void *usb_task_mgr_get_ep_iface(UsbTaskMgr *self);
void *usb_task_mgr_get_vendor_iface(UsbTaskMgr *self);
void usb_task_mgr_init_luns(UsbTaskMgr *self, void **media_drvs, void **leds, int count);
void usb_task_mgr_new(UsbTaskMgr *self);
void usb_task_mgr_delete(UsbTaskMgr *self, uint param_2);
void usb_task_mgr_init_vendor_ctx(UsbTaskMgr *self);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
uint32_t get_sram_buffer_pointer(void);
void init_object_with_two_ids_104b02ba(int *param_1,uint32_t param_2);
void invoke_virtual_slot_with_zero(int *param_1, uint32_t param_x1);
void invoke_virtual_slot_two_and_call_two_helpers(int *param_1);
void call_single_helper_on_object_104b0406(uint32_t *param_1);
void forward_params_to_unnamed_callee(uint32_t param_1,void *param_2,void *param_3,int param_4);
void alloc_and_zero_small_struct_104b046c(uint32_t *param_1);
void free_heap_if_flag_set_104b0490(int param_1,uint param_2);
void init_object_with_two_ids_104b04a8(void *param_1);

#endif /* K10D_USB_TASK_MGR_H */
