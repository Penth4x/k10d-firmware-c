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


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
void * get_or_init_singleton_104ace60(void);
uint32_t store_and_init_pointer(cls_105b7418 *param_1);
uint32_t invoke_virtual_slot_one_104aceb4(cls_105b7418 *param_1);
void release_slot4_resource(cls_105b7418 *param_1);
cls_1059e380 * cls_105b7418_new(cls_105b7418 *param_1);
void cls_105b7418_delete(cls_105b7418 *param_1,uint param_2);

#endif /* K10D_USB_HDC_SUBSYSTEM_H */
