#ifndef K10D_USB_MODE_CONFIG_H
#define K10D_USB_MODE_CONFIG_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint8_t * usb_mode_config_new(uint8_t *param_1,uint8_t param_2,uint8_t param_3,uint8_t param_4);
void usb_mode_config_delete(int param_1,uint param_2);
uint32_t usb_mode_config_alloc(byte *param_1);
void usb_mode_config_teardown(int param_1);
uint32_t usb_mode_config_set_ep0_pipe(uint32_t param_1,uint32_t param_2);
uint32_t usb_mode_config_set_msc_pipe(uint32_t param_1,uint32_t param_2);
uint32_t usb_mode_config_set_ptp_pipe(uint32_t param_1,uint32_t param_2);
uint32_t usb_mode_config_set_ep0_ep(uint32_t param_1,uint32_t param_2,uint32_t param_3);
uint32_t usb_mode_config_set_msc_ep(uint32_t param_1,uint32_t param_2,uint32_t param_3);
uint32_t usb_mode_config_set_ptp_ep(uint32_t param_1,uint32_t param_2,uint32_t param_3);
uint32_t usb_mode_config_activate(byte *param_1);

#endif /* K10D_USB_MODE_CONFIG_H */
