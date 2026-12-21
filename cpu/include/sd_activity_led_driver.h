#ifndef K10D_SD_ACTIVITY_LED_DRIVER_H
#define K10D_SD_ACTIVITY_LED_DRIVER_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "irq_driver_base.h"
#include "gpio_pin_driver.h"

/*
 * SdActivityLedDriver (cls_105c2120, 0x14 bytes) — inherits IrqSourceDriverBase
 * (primary vtable 0x105c2120, secondary vtable 0x105c2148) and controls the SD
 * card activity LED via GPIO service 0x7f.
 */
typedef struct SdActivityLedDriver {
    IrqSourceDriverBase base;    /* +0x00..+0x0f */
    GpioPinDriver      *led_pin; /* +0x10: GPIO pin driver (service ID 0x7f) */
} SdActivityLedDriver;

_Static_assert(sizeof(SdActivityLedDriver) == 0x14, "SdActivityLedDriver size");
_Static_assert(offsetof(SdActivityLedDriver, base)    == 0x00, "SdActivityLedDriver.base");
_Static_assert(offsetof(SdActivityLedDriver, led_pin) == 0x10, "SdActivityLedDriver.led_pin");

SdActivityLedDriver *sd_activity_led_driver_new(SdActivityLedDriver *self);
void                 sd_activity_led_driver_delete(SdActivityLedDriver *self, uint32_t flags);
uint32_t             sd_activity_led_driver_init(SdActivityLedDriver *self);
uint32_t             sd_activity_led_driver_start(void);
uint32_t             sd_activity_led_driver_stop_noop(uint32_t self_raw);
void                 sd_activity_led_driver_on(SdActivityLedDriver *self);
void                 sd_activity_led_driver_off(SdActivityLedDriver *self);

#endif /* K10D_SD_ACTIVITY_LED_DRIVER_H */
