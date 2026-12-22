#ifndef K10D_USB_DESC_BASE_H
#define K10D_USB_DESC_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_xfer_buf.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct UsbDescBase {
    uint8_t *buf;       /* +0x00: descriptor byte buffer */
    uint8_t len;        /* +0x04: bLength / total descriptor length */
    uint8_t desc_type;  /* +0x05: bDescriptorType (1=dev,2=cfg,4=if,5=ep,6=qual,7=other) */
    uint8_t pad_06[2];  /* +0x06 */
    uint32_t vtable;    /* +0x08: 0x105b7e2c */
} UsbDescBase;

_Static_assert(sizeof(UsbDescBase) == 0x0c, "UsbDescBase size");
_Static_assert(offsetof(UsbDescBase, buf) == 0x00, "UsbDescBase.buf");
_Static_assert(offsetof(UsbDescBase, len) == 0x04, "UsbDescBase.len");
_Static_assert(offsetof(UsbDescBase, desc_type) == 0x05, "UsbDescBase.desc_type");
_Static_assert(offsetof(UsbDescBase, vtable) == 0x08, "UsbDescBase.vtable");

UsbDescBase *usb_desc_base_new(UsbDescBase *self, int len, uint8_t desc_type);
void usb_desc_base_delete(UsbDescBase *self, uint param_2);
void usb_desc_base_write_to_buf(UsbDescBase *self, UsbXferBuf *dst, uint max_len);
bool usb_desc_base_set_u8(UsbDescBase *self, uint8_t val, uint offset);
uint32_t usb_desc_base_set_u16(UsbDescBase *self, uint32_t val, uint offset, int little_endian);
uint32_t usb_desc_base_set_u32(UsbDescBase *self, uint32_t val, uint offset, int little_endian);
bool usb_desc_base_copy_bytes(UsbDescBase *self, uint8_t *src, int len, int offset);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
cls_105b7e2c * cls_105b7e2c_new(cls_105b7e2c *param_1,int param_2,uint8_t param_3);
void cls_105b7e2c_delete(cls_105b7e2c *param_1,uint param_2);
void copy_clamped_length_bytes(cls_105d6d30 *param_1,int *param_2,uint param_3);
bool set_byte_in_buffer_if_in_range(cls_105b7e2c *param_1,uint8_t param_2,uint param_3);
uint32_t insert_element_at_index(cls_105b7e2c *param_1,uint32_t param_2,uint param_3,int param_4);
uint32_t validate_and_dispatch_aligned_request(int *param_1,uint32_t param_2,uint param_3,int param_4);
bool check_and_copy_buffer_region(int *param_1,uint8_t *param_2,int param_3,int param_4);

#endif /* K10D_USB_DESC_BASE_H */
