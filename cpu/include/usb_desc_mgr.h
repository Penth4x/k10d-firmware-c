#ifndef K10D_USB_DESC_MGR_H
#define K10D_USB_DESC_MGR_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbDescMgr {
    void *str_descs;           /* +0x00 */
    void *ep_descs_0;          /* +0x04 */
    void *ep_descs_1;          /* +0x08 */
    void **iface_descs;        /* +0x0c: 2 entries */
    void **cfg_descs;          /* +0x10: 4 entries */
    void **dev_descs;          /* +0x14: 4 entries */
    void **other_speed_descs;  /* +0x18: 4 entries */
    void **dev_qual_descs;     /* +0x1c: 4 entries */
    uint8_t num_modes;         /* +0x20: 4 */
    uint8_t speed_mode;        /* +0x21: 1 (HS/FS) or 2 */
    uint8_t pad_22[2];         /* +0x22 */
} UsbDescMgr;

_Static_assert(sizeof(UsbDescMgr) == 0x24, "UsbDescMgr size");
_Static_assert(offsetof(UsbDescMgr, str_descs) == 0x00, "UsbDescMgr.str_descs");
_Static_assert(offsetof(UsbDescMgr, ep_descs_0) == 0x04, "UsbDescMgr.ep_descs_0");
_Static_assert(offsetof(UsbDescMgr, ep_descs_1) == 0x08, "UsbDescMgr.ep_descs_1");
_Static_assert(offsetof(UsbDescMgr, iface_descs) == 0x0c, "UsbDescMgr.iface_descs");
_Static_assert(offsetof(UsbDescMgr, cfg_descs) == 0x10, "UsbDescMgr.cfg_descs");
_Static_assert(offsetof(UsbDescMgr, dev_descs) == 0x14, "UsbDescMgr.dev_descs");
_Static_assert(offsetof(UsbDescMgr, other_speed_descs) == 0x18, "UsbDescMgr.other_speed_descs");
_Static_assert(offsetof(UsbDescMgr, dev_qual_descs) == 0x1c, "UsbDescMgr.dev_qual_descs");
_Static_assert(offsetof(UsbDescMgr, num_modes) == 0x20, "UsbDescMgr.num_modes");
_Static_assert(offsetof(UsbDescMgr, speed_mode) == 0x21, "UsbDescMgr.speed_mode");

uint8_t usb_desc_cfg_get_type(const uint8_t *cfg);
uint32_t usb_desc_cfg_get_id(const void *cfg);
UsbDescMgr *usb_desc_mgr_get_instance(void);
uint32_t usb_desc_mgr_init(UsbDescMgr *self, int cfg);
void usb_desc_mgr_teardown(UsbDescMgr *self);
void usb_desc_mgr_select_speed(UsbDescMgr *self, int dst, int mode, int speed);
uint32_t usb_desc_mgr_build_strings(UsbDescMgr *self, int param_2, int param_3, uint16_t *param_4, uint8_t *param_5, uint32_t *param_6);
uint32_t usb_desc_mgr_build_endpoints(UsbDescMgr *self, uint32_t param_2, int param_3);
uint32_t usb_desc_mgr_build_interfaces(UsbDescMgr *self, uint32_t param_2, int param_3);
uint32_t usb_desc_mgr_build_configs(UsbDescMgr *self, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
uint32_t usb_desc_mgr_build_other_speed(UsbDescMgr *self, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
uint32_t usb_desc_mgr_build_device_desc(UsbDescMgr *self, uint32_t param_2, uint32_t param_3, uint32_t param_4, uint8_t param_5, uint32_t param_6, uint32_t param_7, uint32_t param_8, uint32_t param_9);
uint32_t usb_desc_mgr_build_dev_qual(UsbDescMgr *self, int param_2, uint32_t param_3, int param_4);
void usb_desc_mgr_new(UsbDescMgr *self);
void usb_desc_mgr_delete(UsbDescMgr *self, uint param_2);


/* Remaining USB module declarations moved verbatim from cpu/include/funcs.h */
uint8_t read_first_byte_104b0a4e(uint8_t *param_1);
uint32_t get_field_at_offset_8_104b0a58(int param_1);
uint32_t get_or_init_sram_block_104b0a5e(void);
uint32_t init_pipeline_object_array(uint32_t *param_1,int param_2);
void free_struct_member_pointers(uint32_t *param_1);
uint32_t build_nested_object_array(void *param_1,int param_2,int param_3,uint16_t *param_4,uint8_t *param_5,
            uint32_t *param_6);
uint32_t build_object_array_from_table(void *param_1,uint32_t param_2,int param_3);
uint32_t build_class_array_from_ram_table(void *param_1,uint32_t param_2,int param_3);
uint32_t build_event_list_from_arrays_104b125a(void *param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7);
uint32_t build_event_list_from_arrays_104b12f2(void *param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7);
uint32_t create_object_with_five_params(void *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
            uint8_t param_5,uint32_t param_6,uint32_t param_7,uint32_t param_8,
            uint32_t param_9);
uint32_t create_object_with_helper(void *param_1,int param_2,uint32_t param_3,int param_4);
void init_36_byte_struct(uint32_t *param_1);
void free_heap_if_flag_set_104b1480(int param_1,uint param_2);

#endif /* K10D_USB_DESC_MGR_H */
