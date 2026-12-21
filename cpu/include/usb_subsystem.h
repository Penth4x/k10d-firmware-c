#ifndef K10D_USB_SUBSYSTEM_H
#define K10D_USB_SUBSYSTEM_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_device_facade.h"
#include "usb_task_mgr.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbSubsystem {
    uint32_t vtable;              /* +0x00: 0x105b8204 (extends cls_1059e380), singleton @ 0x8004928c */
} UsbSubsystem;

_Static_assert(sizeof(UsbSubsystem) == 0x04, "UsbSubsystem size");
_Static_assert(offsetof(UsbSubsystem, vtable) == 0x00, "UsbSubsystem.vtable");

UsbSubsystem *usb_subsystem_new(UsbSubsystem *self);
void usb_subsystem_delete(UsbSubsystem *self, uint param_2);
UsbSubsystem *usb_subsystem_get_instance(void);
uint32_t usb_subsystem_init(UsbSubsystem *self);
uint32_t usb_subsystem_start(UsbSubsystem *self, uint32_t param_2);
void usb_subsystem_teardown(void);
void usb_subsystem_diag_stack(void);
uint32_t usb_subsystem_get_hdc_iface(void);
uint32_t usb_subsystem_get_ep_iface(void);
uint32_t usb_subsystem_get_vendor_iface(void);
void usb_subsystem_on_vbus(UsbSubsystem *self, uint32_t param_2);
void usb_subsystem_bind_dev_to_task(UsbSubsystem *self, UsbDeviceFacade *dev, UsbTaskMgr *task);
void usb_subsystem_bind_task_to_dev(UsbSubsystem *self, UsbTaskMgr *task, UsbDeviceFacade *dev);
void usb_subsystem_attach_luns(UsbSubsystem *self, UsbTaskMgr *task, UsbDeviceFacade *dev);

#endif /* K10D_USB_SUBSYSTEM_H */
