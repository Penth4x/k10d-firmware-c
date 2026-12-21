#ifndef K10D_USB_MODE_REGISTRY_H
#define K10D_USB_MODE_REGISTRY_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "usb_mode_config.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UsbModeRegistry {
    uint8_t rows;                 /* +0x00 */
    uint8_t cols;                 /* +0x01 */
    uint16_t active_key;          /* +0x02 */
    uint16_t *keys;               /* +0x04 */
    UsbModeConfig **configs;      /* +0x08 */
} UsbModeRegistry;

_Static_assert(sizeof(UsbModeRegistry) == 0x0c, "UsbModeRegistry size");
_Static_assert(offsetof(UsbModeRegistry, rows) == 0x00, "UsbModeRegistry.rows");
_Static_assert(offsetof(UsbModeRegistry, cols) == 0x01, "UsbModeRegistry.cols");
_Static_assert(offsetof(UsbModeRegistry, active_key) == 0x02, "UsbModeRegistry.active_key");
_Static_assert(offsetof(UsbModeRegistry, keys) == 0x04, "UsbModeRegistry.keys");
_Static_assert(offsetof(UsbModeRegistry, configs) == 0x08, "UsbModeRegistry.configs");

UsbModeRegistry *usb_mode_registry_new(UsbModeRegistry *self, uint8_t rows, uint8_t cols);
void usb_mode_registry_delete(UsbModeRegistry *self, uint param_2);
uint32_t usb_mode_registry_alloc(UsbModeRegistry *self);
void usb_mode_registry_teardown(UsbModeRegistry *self);
uint32_t usb_mode_registry_stub_one(UsbModeRegistry *self);
uint32_t usb_mode_registry_register(UsbModeRegistry *self, UsbModeConfig *cfg, ushort lo, short hi);
uint32_t usb_mode_registry_switch(UsbModeRegistry *self, ushort r5_in, short r6_in);
uint16_t usb_mode_registry_get_active_key(UsbModeRegistry *self);
ushort usb_mode_registry_pack_key(UsbModeRegistry *self, ushort lo, short hi);

#endif /* K10D_USB_MODE_REGISTRY_H */
