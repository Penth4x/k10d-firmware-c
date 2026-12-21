#ifndef K10D_USB_MSC_BLOCK_DEV_H
#define K10D_USB_MSC_BLOCK_DEV_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint32_t * usb_msc_block_dev_new(uint32_t *param_1);
void usb_msc_block_dev_delete(int param_1,uint param_2);
void usb_msc_block_dev_attach(int *param_1,int param_2);
uint32_t usb_msc_block_dev_is_ready(int *param_1);
uint32_t usb_msc_block_dev_set_prevent(int *param_1,int param_2,int param_3);
uint32_t usb_msc_block_dev_eject(int param_1);
uint32_t usb_msc_block_dev_load_media(int *param_1);
int usb_msc_block_dev_get_sector_count(int *param_1);
int usb_msc_block_dev_read_sectors(int *param_1,void *param_2,uint32_t param_3,uint32_t param_4);
int usb_msc_block_dev_write_sectors(int *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
int usb_msc_block_dev_verify_sectors(int *param_1,uint32_t param_2,uint32_t param_3);
uint32_t usb_msc_block_dev_check_read(int *param_1,uint param_2,int param_3);
int usb_msc_block_dev_check_write(int param_1, uint32_t param_2, uint32_t param_3);
uint32_t usb_msc_block_dev_check_lba_range(void *param_1,uint param_2,int param_3);
uint32_t usb_msc_block_dev_set_power(int *param_1,int param_2);

#endif /* K10D_USB_MSC_BLOCK_DEV_H */
