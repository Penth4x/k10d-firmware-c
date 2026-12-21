/*
 * SdActivityLedDriver (cls_105c2120, 0x14 bytes) — SD card activity LED driver.
 * Consolidated from cpu/src/255_debug_menu_settings/ (7 functions).
 */
#include "sd_activity_led_driver.h"
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "service_registry.h"

/* @k10d cls_105c2120_new @ 0x104ea644
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105c2120; returns param_1)
 * unit: hardware
 * @end */
SdActivityLedDriver *sd_activity_led_driver_new(SdActivityLedDriver *self)
{
    if ((self != (SdActivityLedDriver *)0) ||
        (self = (SdActivityLedDriver *)heap_alloc((void *)sizeof(SdActivityLedDriver)),
         self != (SdActivityLedDriver *)0)) {
        irq_source_driver_base_new(&self->base);
        self->base.base.vtable = 0x105c2120U/*ROM*/;
        self->base.irq_slot.vtable = 0x105c2148U/*ROM*/;
        self->led_pin = (GpioPinDriver *)0;
    }
    return self;
}

/* @k10d cls_105c2120_delete @ 0x104ea68a
 * name: verified (structural evidence: stores vtable 0x105c2120 to *this; heap_free(this) under (param_2 & 1))
 * unit: hardware
 * @end */
void sd_activity_led_driver_delete(SdActivityLedDriver *self, uint32_t flags)
{
    if (self != (SdActivityLedDriver *)0) {
        self->base.base.vtable = 0x105c2120U/*ROM*/;
        self->base.irq_slot.vtable = 0x105c2148U/*ROM*/;
        irq_source_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d init_object_with_two_ids_104ea6cc @ 0x104ea6cc
 * name: verified (SdActivityLedDriver vslot[2] init: looks up GPIO service 0x7f, sets GPIO mode + output)
 * unit: hardware
 * @end */
uint32_t sd_activity_led_driver_init(SdActivityLedDriver *self)
{
    ServiceRegistry *reg = service_registry_get_instance();
    GpioPinDriver *pin = (GpioPinDriver *)(uintptr_t)service_registry_lookup(reg, 0x7fU);
    self->led_pin = pin;
    gpio_pin_driver_set_gpio_mode(pin);
    gpio_pin_driver_set_output(self->led_pin);
    return 1U;
}

/* @k10d return_1_stub_104ea704 @ 0x104ea704
 * name: verified (SdActivityLedDriver vslot[3] start stub, returns 1)
 * unit: hardware
 * @end */
uint32_t sd_activity_led_driver_start(void)
{
    return 1U;
}

/* @k10d empty_stub_104ea708 @ 0x104ea708
 * name: verified (SdActivityLedDriver stop no-op bare ret)
 * unit: hardware
 * @end */
uint32_t sd_activity_led_driver_stop_noop(uint32_t self_raw)
{
    return self_raw;
}

/* @k10d call_subroutine_on_field_16_104ea70a @ 0x104ea70a
 * name: verified (SdActivityLedDriver: turns SD activity LED on via gpio_pin_driver_set_data)
 * unit: hardware
 * @end */
void sd_activity_led_driver_on(SdActivityLedDriver *self)
{
    gpio_pin_driver_set_data(self->led_pin);
}

/* @k10d invoke_object_method_at_offset_0x10_104ea71c @ 0x104ea71c
 * name: verified (SdActivityLedDriver: turns SD activity LED off via gpio_pin_driver_clear_data)
 * unit: hardware
 * @end */
void sd_activity_led_driver_off(SdActivityLedDriver *self)
{
    gpio_pin_driver_clear_data(self->led_pin);
}
