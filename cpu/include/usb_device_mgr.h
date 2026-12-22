#ifndef K10D_USB_DEVICE_MGR_H
#define K10D_USB_DEVICE_MGR_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_device_task.h"
#include "usb_ep0_pipe.h"
#include "usb_msc_data_pipe.h"
#include "usb_ptp_data_pipe.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbDeviceMgr {
    void **ep_set_0;            /* +0x00 */
    void **ep_set_1;            /* +0x04 */
    void **ctrl_pipes_0;        /* +0x08 */
    void **ctrl_pipes_1;        /* +0x0c */
    void **ctrl_pipes_2;        /* +0x10 */
    void **std_reqs;            /* +0x14 */
    uint8_t mode_count;         /* +0x18: 4 */
    uint8_t pad_19[3];          /* +0x19 */
    void **mode_tables;         /* +0x1c */
    void *mode_ring;            /* +0x20 */
    void *req_get_max_lun;      /* +0x24: bRequest 0xfe (cls_105d70a0) */
    void *req_ptp_cancel;       /* +0x28: bRequest 0x64 (cls_105fa6fc) */
    void *req_ptp_reset;        /* +0x2c: bRequest 0x66/0xff (cls_105fa6d4) */
    void *req_ptp_status;       /* +0x30: bRequest 0x67 (cls_105fa6ac) */
    void **ep0_handlers;        /* +0x34 */
    void *field_38;             /* +0x38 */
    UsbEp0Pipe *ep0_pipe;       /* +0x3c */
    UsbMscDataPipe *msc_pipe;   /* +0x40 */
    UsbPtpDataPipe *ptp_pipe;   /* +0x44 */
    UsbDeviceTask *dev_task;    /* +0x48 */
} UsbDeviceMgr;

_Static_assert(sizeof(UsbDeviceMgr) == 0x4c, "UsbDeviceMgr size");
_Static_assert(offsetof(UsbDeviceMgr, ep_set_0) == 0x00, "UsbDeviceMgr.ep_set_0");
_Static_assert(offsetof(UsbDeviceMgr, mode_count) == 0x18, "UsbDeviceMgr.mode_count");
_Static_assert(offsetof(UsbDeviceMgr, mode_tables) == 0x1c, "UsbDeviceMgr.mode_tables");
_Static_assert(offsetof(UsbDeviceMgr, mode_ring) == 0x20, "UsbDeviceMgr.mode_ring");
_Static_assert(offsetof(UsbDeviceMgr, req_get_max_lun) == 0x24, "UsbDeviceMgr.req_get_max_lun");
_Static_assert(offsetof(UsbDeviceMgr, ep0_pipe) == 0x3c, "UsbDeviceMgr.ep0_pipe");
_Static_assert(offsetof(UsbDeviceMgr, msc_pipe) == 0x40, "UsbDeviceMgr.msc_pipe");
_Static_assert(offsetof(UsbDeviceMgr, ptp_pipe) == 0x44, "UsbDeviceMgr.ptp_pipe");
_Static_assert(offsetof(UsbDeviceMgr, dev_task) == 0x48, "UsbDeviceMgr.dev_task");

UsbDeviceMgr *usb_device_mgr_get_instance(void);
uint32_t usb_device_mgr_init(UsbDeviceMgr *self, uint32_t cfg);
void usb_device_mgr_start(UsbDeviceMgr *self, uint32_t param_x1);
void usb_device_mgr_teardown(UsbDeviceMgr *self);
void usb_device_mgr_diag_stack(UsbDeviceMgr *self);
void usb_device_mgr_set_ep_cb(UsbDeviceMgr *self, void *cb);
void usb_device_mgr_on_vbus(UsbDeviceMgr *self, uint32_t param_x1);
void *usb_device_mgr_get_hdc_iface(UsbDeviceMgr *self);
void usb_device_mgr_set_max_lun(UsbDeviceMgr *self, char num_luns);
int usb_device_mgr_build_ep_array(UsbDeviceMgr *self, uint32_t param_2, void *param_3, int param_4);
int usb_device_mgr_build_ctrl_pipes(UsbDeviceMgr *self, ushort param_2, uint16_t param_3);
int usb_device_mgr_build_ep0_handlers(UsbDeviceMgr *self, ushort param_2, int param_3, int param_4);
int usb_device_mgr_build_get_desc_req(UsbDeviceMgr *self, uint32_t param_2, uint32_t param_3);
int usb_device_mgr_build_std_reqs(UsbDeviceMgr *self, byte *param_2);
uint32_t *usb_device_mgr_build_class_reqs(UsbDeviceMgr *self, uint32_t param_x1);
uint32_t usb_device_mgr_register_all_reqs(UsbDeviceMgr *self, int param_2, uint32_t param_3, uint32_t param_4, uint32_t param_5);
void usb_device_mgr_new(UsbDeviceMgr *self);
void usb_device_mgr_delete(UsbDeviceMgr *self, uint param_2);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
uint32_t get_or_init_ram_buffer_104b172a(void);
uint32_t init_object_with_subobjects_104b1762(int *param_1,uint32_t param_2);
void invoke_virtual_slot_3_on_object_array(int *param_1, uint32_t param_x1);
void release_object_member_refs(int *param_1);
void call_helper_with_offset_field_104b1e62(int param_1);
void update_object_state_and_call_vtable(int param_1,uint32_t param_2);
void invoke_virtual_method_on_nested_object_104b1ea6(int param_1, uint32_t param_x1);
int map_array_with_helper(void *param_1,uint32_t param_2,void *param_3,int param_4);
int alloc_two_object_array(void *param_1,ushort param_2,uint16_t param_3);
int allocate_two_element_array(void *param_1,ushort param_2,int param_3,int param_4);
int build_object_with_nested_refs(int param_1,uint32_t param_2,uint32_t param_3);
int build_object_array_from_source(void *param_1,byte *param_2);
uint32_t * build_four_entry_parameter_table(int *param_1, uint32_t param_x1);
uint32_t configure_parameter_array(int param_1,int param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5);
void alloc_and_zero_struct_104b247a(uint32_t *param_1);
void free_heap_if_flag_set_104b24e0(int param_1,uint param_2);

#endif /* K10D_USB_DEVICE_MGR_H */
