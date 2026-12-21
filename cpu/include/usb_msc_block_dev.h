#ifndef K10D_USB_MSC_BLOCK_DEV_H
#define K10D_USB_MSC_BLOCK_DEV_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbMscBlockDev {
    void *media_drv;         /* +0x00: underlying media block driver */
    void *activity_led;      /* +0x04: card activity LED controller */
    uint32_t sector_size;    /* +0x08: bytes per sector (e.g. 512) */
    int32_t power_state;     /* +0x0c: 4=active, 3=stopped, 2=standby, 1=idle */
    int32_t media_state;     /* +0x10: 0=uninit, 1=not_ready, 2=ro, 3=ready */
    uint8_t write_protected; /* +0x14 */
    uint8_t prevent_flag;    /* +0x15 */
    uint8_t prevent_removal; /* +0x16 */
    uint8_t pad_17;          /* +0x17 */
} UsbMscBlockDev;

_Static_assert(sizeof(UsbMscBlockDev) == 0x18, "UsbMscBlockDev size");
_Static_assert(offsetof(UsbMscBlockDev, media_drv) == 0x00, "UsbMscBlockDev.media_drv");
_Static_assert(offsetof(UsbMscBlockDev, activity_led) == 0x04, "UsbMscBlockDev.activity_led");
_Static_assert(offsetof(UsbMscBlockDev, sector_size) == 0x08, "UsbMscBlockDev.sector_size");
_Static_assert(offsetof(UsbMscBlockDev, power_state) == 0x0c, "UsbMscBlockDev.power_state");
_Static_assert(offsetof(UsbMscBlockDev, media_state) == 0x10, "UsbMscBlockDev.media_state");
_Static_assert(offsetof(UsbMscBlockDev, write_protected) == 0x14, "UsbMscBlockDev.write_protected");
_Static_assert(offsetof(UsbMscBlockDev, prevent_flag) == 0x15, "UsbMscBlockDev.prevent_flag");
_Static_assert(offsetof(UsbMscBlockDev, prevent_removal) == 0x16, "UsbMscBlockDev.prevent_removal");

UsbMscBlockDev *usb_msc_block_dev_new(UsbMscBlockDev *self);
void usb_msc_block_dev_delete(UsbMscBlockDev *self, uint param_2);
void usb_msc_block_dev_attach(UsbMscBlockDev *self, void *media_drv);
uint32_t usb_msc_block_dev_is_ready(UsbMscBlockDev *self);
uint32_t usb_msc_block_dev_set_prevent(UsbMscBlockDev *self, int param_2, int param_3);
uint32_t usb_msc_block_dev_eject(UsbMscBlockDev *self);
uint32_t usb_msc_block_dev_load_media(UsbMscBlockDev *self);
int usb_msc_block_dev_get_sector_count(UsbMscBlockDev *self);
int usb_msc_block_dev_read_sectors(UsbMscBlockDev *self, void *buf, uint32_t lba, uint32_t count);
int usb_msc_block_dev_write_sectors(UsbMscBlockDev *self, uint32_t lba, uint32_t count, uint32_t buf);
int usb_msc_block_dev_verify_sectors(UsbMscBlockDev *self, uint32_t lba, uint32_t count);
uint32_t usb_msc_block_dev_check_read(UsbMscBlockDev *self, uint lba, int count);
int usb_msc_block_dev_check_write(UsbMscBlockDev *self, uint32_t lba, uint32_t count);
uint32_t usb_msc_block_dev_check_lba_range(UsbMscBlockDev *self, uint lba, int count);
uint32_t usb_msc_block_dev_set_power(UsbMscBlockDev *self, int state);

#endif /* K10D_USB_MSC_BLOCK_DEV_H */
