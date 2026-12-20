/* ---------------------------------------------------------------------------
 * usb_host_channel.h — UsbHostChannel (vtable 0x105ab720, 0x2c bytes: USB/PTP tether storage transfer channel), 20 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef USB_HOST_CHANNEL_H
#define USB_HOST_CHANNEL_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t * usb_host_channel_new(uint32_t *param_1);
void usb_host_channel_delete(cls_105ab720 *param_1, uint param_2);
bool usb_host_channel_init(int param_1);
uint32_t usb_host_channel_start(void);
uint32_t usb_host_channel_stop(uint32_t param_1);
bool usb_host_channel_open_file(int *param_1,uint32_t param_2,uint32_t param_3);
bool usb_host_channel_close_file(int *param_1);
bool usb_host_channel_abort(int *param_1);
bool usb_host_channel_read(int *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
bool usb_host_channel_write(int *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
uint8_t usb_host_channel_is_locked(int param_1);
uint32_t usb_host_channel_on_transfer(int *param_1,uint32_t param_2,int param_3);
uint32_t usb_host_channel_lock(int param_1);
uint32_t usb_host_channel_unlock(void *param_1);
uint32_t usb_host_channel_on_open_ack(void *param_1,int param_2);
uint32_t usb_host_channel_fill_write_hdr(void *param_1,int param_2);
uint32_t usb_host_channel_on_close_ack(void *param_1);
void usb_host_channel_set_pending(void *param_1,uint32_t param_2,uint32_t param_3);
void usb_host_channel_clear_pending(int param_1);
bool usb_host_channel_wait_ack(void *param_1,uint32_t param_2);

#endif /* USB_HOST_CHANNEL_H */
