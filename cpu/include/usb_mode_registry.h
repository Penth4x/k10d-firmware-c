#ifndef K10D_USB_MODE_REGISTRY_H
#define K10D_USB_MODE_REGISTRY_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint8_t * usb_mode_registry_new(uint8_t *param_1,uint8_t param_2,uint8_t param_3);
void usb_mode_registry_delete(int param_1,uint param_2);
uint32_t usb_mode_registry_alloc(byte *param_1);
void usb_mode_registry_teardown(int param_1);
uint32_t usb_mode_registry_stub_one(uint32_t param_x0);
uint32_t usb_mode_registry_register(byte *param_1,int param_2,ushort param_3,short param_4);
uint32_t usb_mode_registry_switch(byte *param_1,ushort r5_in,short r6_in);
uint16_t usb_mode_registry_get_active_key(void *param_1);
ushort usb_mode_registry_pack_key(void *param_1,ushort param_2,short param_3);

#endif /* K10D_USB_MODE_REGISTRY_H */
