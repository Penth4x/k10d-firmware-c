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

#endif /* K10D_USB_TASK_MGR_H */
