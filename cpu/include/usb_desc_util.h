#ifndef K10D_USB_DESC_UTIL_H
#define K10D_USB_DESC_UTIL_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdint.h>

uint16_t usb_bswap16(uint16_t param_1);
char usb_strlen8(char *param_1);

#endif /* K10D_USB_DESC_UTIL_H */
