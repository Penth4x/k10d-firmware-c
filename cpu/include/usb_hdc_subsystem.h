#ifndef K10D_USB_HDC_SUBSYSTEM_H
#define K10D_USB_HDC_SUBSYSTEM_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_hdc_mgr.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbHdcSubsystem {
    uint32_t vtable;            /* +0x00 (0x105b7418, derives cls_1059e380) */
    UsbHdcMgr *mgr;             /* +0x04 */
} UsbHdcSubsystem;

_Static_assert(sizeof(UsbHdcSubsystem) == 0x08, "UsbHdcSubsystem size");
_Static_assert(offsetof(UsbHdcSubsystem, mgr) == 0x04, "UsbHdcSubsystem.mgr");

UsbHdcSubsystem *usb_hdc_subsystem_get_instance(void);
uint32_t usb_hdc_subsystem_init(UsbHdcSubsystem *self);
uint32_t usb_hdc_subsystem_start(UsbHdcSubsystem *self);
void usb_hdc_subsystem_stop(UsbHdcSubsystem *self);
UsbHdcSubsystem *usb_hdc_subsystem_new(UsbHdcSubsystem *self);
void usb_hdc_subsystem_delete(UsbHdcSubsystem *self, uint param_2);

#endif /* K10D_USB_HDC_SUBSYSTEM_H */
