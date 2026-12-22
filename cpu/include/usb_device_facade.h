#ifndef K10D_USB_DEVICE_FACADE_H
#define K10D_USB_DEVICE_FACADE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbDeviceFacade {
    uint8_t tag;                  /* +0x00: 1-byte singleton marker @ 0x80049284 */
} UsbDeviceFacade;

_Static_assert(sizeof(UsbDeviceFacade) == 0x01, "UsbDeviceFacade size");
_Static_assert(offsetof(UsbDeviceFacade, tag) == 0x00, "UsbDeviceFacade.tag");

UsbDeviceFacade *usb_device_facade_get_instance(void);
uint32_t usb_device_facade_init(UsbDeviceFacade *self, uint32_t param_2);
uint32_t usb_device_facade_start(UsbDeviceFacade *self, uint32_t param_2);
void usb_device_facade_teardown(UsbDeviceFacade *self);
void usb_device_facade_diag_stack(void);
uint32_t usb_device_facade_get_hdc_iface(void);
void usb_device_facade_set_ep_cb(UsbDeviceFacade *self, void *cb);
void usb_device_facade_on_vbus(UsbDeviceFacade *self, uint32_t param_2);
void usb_device_facade_set_max_lun(UsbDeviceFacade *self, uint32_t param_2);
void usb_device_facade_new(UsbDeviceFacade *self);
void usb_device_facade_delete(UsbDeviceFacade *self, uint param_2);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
uint32_t get_or_init_sram_block_104b3d52(void);
uint32_t call_helper_with_param_two_104b3d84(uint32_t param_1,uint32_t param_2);
uint32_t call_helper_with_param_two_104b3da4(uint32_t param_1,uint32_t param_2);
void call_two_unnamed_helpers_104b3dc4(uint32_t param_x0);
void call_two_unnamed_helpers_104b3dda(void);
uint32_t call_two_helpers_and_return_104b3df8(void);
void FUN_104b3e0e(uint32_t param_1,uint32_t param_2);
void forward_param_to_helper_104b3e2c(uint32_t param_1,uint32_t param_2);
void call_handler_with_fetched_arg_104b3e4a(uint32_t param_1,uint32_t param_2);
void alloc_one_byte_if_null_104b3e68(int param_1);
void free_heap_if_flag_set_104b3e7c(int param_1,uint param_2);

#endif /* K10D_USB_DEVICE_FACADE_H */
