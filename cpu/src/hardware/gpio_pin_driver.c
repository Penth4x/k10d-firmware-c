#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"
#include "gpio_pin_driver.h"

/* @k10d cls_105a023c_new @ 0x104396d6
 * name: verified (GpioPinDriver constructor; 0x30 B, vtables 0x105a023c/0x105a0264)
 * unit: hardware
 * @end */
GpioPinDriver *gpio_pin_driver_new(GpioPinDriver *self, const GpioPinConfig *cfg)
{
    if ((self != (GpioPinDriver *)0) ||
        (self = (GpioPinDriver *)heap_alloc((void *)sizeof(GpioPinDriver)),
         self != (GpioPinDriver *)0)) {
        irq_source_driver_base_new(&self->base);
        self->base.base.vtable = (uint32_t)(void *)0x105a023c/*ROM*/;
        self->base.irq_slot.vtable = (uint32_t)(void *)0x105a0264/*ROM*/;
        self->pdr_reg = cfg->pdr_reg;
        self->ddr_reg = cfg->ddr_reg;
        self->pfr_reg = cfg->pfr_reg;
        /* Byte-wide bit_mask copy (preserves B-12 fix). */
        self->bit_mask = cfg->bit_mask;
        self->lock = cfg->lock;
        self->ddr_shadow = cfg->ddr_shadow;
        self->pfr_shadow = cfg->pfr_shadow;
        self->pfr_fallback = 0U;
        irq_source_driver_base_register_service(&self->base, (int32_t)cfg->service_id);
        if (self->pfr_reg == (volatile uint8_t *)0) {
            self->pfr_reg = &self->pfr_fallback;
        }
    }
    return self;
}

/* @k10d cls_105a023c_delete @ 0x10439772
 * name: verified (GpioPinDriver deleting destructor)
 * unit: hardware
 * @end */
void gpio_pin_driver_delete(GpioPinDriver *self, uint32_t flags)
{
    if (self != (GpioPinDriver *)0) {
        self->base.base.vtable = (uint32_t)(void *)0x105a023c/*ROM*/;
        self->base.irq_slot.vtable = (uint32_t)(void *)0x105a0264/*ROM*/;
        irq_source_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d cpucom_rx_handler_idle_stub @ 0x104397b4
 * name: verified (GpioPinDriver vslot[2] init stub; returns 1)
 * unit: hardware
 * @end */
uint32_t gpio_pin_driver_init(void)
{
    return 1U;
}

/* @k10d obj_flag_1c_get @ 0x104397b8
 * name: verified (GpioPinDriver vslot[3] start check; byte-wide bit_mask != 0)
 * unit: hardware
 * @end */
bool gpio_pin_driver_is_valid(const GpioPinDriver *self)
{
    return self->bit_mask != 0U;
}

/* @k10d empty_stub_104397c6 @ 0x104397c6
 * name: verified (GpioPinDriver vslot[4] stop no-op; preserves r4 return)
 * unit: hardware
 * @end */
uint32_t gpio_pin_driver_stop_noop(uint32_t arg)
{
    return arg;
}

static inline void gpio_lock(cls_105a2be0 *lock)
{
    if (lock != (cls_105a2be0 *)0) {
        rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(void *)lock));
    }
}

static inline void gpio_unlock(cls_105a2be0 *lock)
{
    if (lock != (cls_105a2be0 *)0) {
        rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(void *)lock));
    }
}

/* @k10d set_bit_in_mmio_register @ 0x104397c8
 * name: verified (GpioPinDriver::write_data — set or clear pin bit in PDR)
 * unit: hardware
 * @end */
void gpio_pin_driver_write_data(GpioPinDriver *self, int level)
{
    uint8_t val;

    gpio_lock(self->lock);
    if (level == 0) {
        val = (uint8_t)(*self->pdr_reg & (uint8_t)(self->bit_mask ^ 0xffU));
    } else {
        val = (uint8_t)(*self->pdr_reg | self->bit_mask);
    }
    *self->pdr_reg = val;
    gpio_unlock(self->lock);
}

/* @k10d clear_flag_with_notify @ 0x10439822
 * name: verified (GpioPinDriver::clear_data — clear pin bit in PDR; 2.1M live hits)
 * unit: hardware
 * @end */
void gpio_pin_driver_clear_data(GpioPinDriver *self)
{
    gpio_lock(self->lock);
    *self->pdr_reg = (uint8_t)(*self->pdr_reg & (uint8_t)(self->bit_mask ^ 0xffU));
    gpio_unlock(self->lock);
}

/* @k10d set_flag_with_notify @ 0x1043986a
 * name: verified (GpioPinDriver::set_data — set pin bit in PDR; 1.9M live hits)
 * unit: hardware
 * @end */
void gpio_pin_driver_set_data(GpioPinDriver *self)
{
    gpio_lock(self->lock);
    *self->pdr_reg = (uint8_t)(*self->pdr_reg | self->bit_mask);
    gpio_unlock(self->lock);
}

/* @k10d test_flag_clear @ 0x104398ac
 * name: verified (GpioPinDriver::is_low — true iff pin bit in PDR is 0; 738K live hits)
 * unit: hardware
 * @end */
bool gpio_pin_driver_is_low(const GpioPinDriver *self)
{
    return (*self->pdr_reg & self->bit_mask) == 0U;
}

/* @k10d test_flag_set @ 0x104398c0
 * name: verified (GpioPinDriver::is_high — true iff pin bit in PDR is 1; 823K live hits)
 * unit: hardware
 * @end */
bool gpio_pin_driver_is_high(const GpioPinDriver *self)
{
    return (*self->pdr_reg & self->bit_mask) != 0U;
}

/* @k10d set_bit_in_pointer_target @ 0x104398d4
 * name: verified (GpioPinDriver::write_dir — set or clear DDR shadow + MMIO)
 * unit: hardware
 * @end */
void gpio_pin_driver_write_dir(GpioPinDriver *self, int is_output)
{
    uint8_t val;

    gpio_lock(self->lock);
    val = *self->ddr_shadow;
    if (is_output == 0) {
        val = (uint8_t)(val & (uint8_t)(self->bit_mask ^ 0xffU));
    } else {
        val = (uint8_t)(val | self->bit_mask);
    }
    *self->ddr_shadow = val;
    *self->ddr_reg = *self->ddr_shadow;
    gpio_unlock(self->lock);
}

/* @k10d clear_flag2_with_notify @ 0x10439938
 * name: verified (GpioPinDriver::set_input — clear pin bit in DDR shadow + MMIO)
 * unit: hardware
 * @end */
void gpio_pin_driver_set_input(GpioPinDriver *self)
{
    gpio_lock(self->lock);
    *self->ddr_shadow = (uint8_t)(*self->ddr_shadow & (uint8_t)(self->bit_mask ^ 0xffU));
    *self->ddr_reg = *self->ddr_shadow;
    gpio_unlock(self->lock);
}

/* @k10d set_flag2_with_notify @ 0x1043998c
 * name: verified (GpioPinDriver::set_output — set pin bit in DDR shadow + MMIO)
 * unit: hardware
 * @end */
void gpio_pin_driver_set_output(GpioPinDriver *self)
{
    gpio_lock(self->lock);
    *self->ddr_shadow = (uint8_t)(*self->ddr_shadow | self->bit_mask);
    *self->ddr_reg = *self->ddr_shadow;
    gpio_unlock(self->lock);
}

/* @k10d set_bit_in_pointered_byte @ 0x10439a02
 * name: verified (GpioPinDriver::write_func — set or clear PFR shadow + MMIO)
 * unit: hardware
 * @end */
void gpio_pin_driver_write_func(GpioPinDriver *self, int is_periph)
{
    uint8_t val;

    gpio_lock(self->lock);
    val = *self->pfr_shadow;
    if (is_periph == 0) {
        val = (uint8_t)(val & (uint8_t)(self->bit_mask ^ 0xffU));
    } else {
        val = (uint8_t)(val | self->bit_mask);
    }
    *self->pfr_shadow = val;
    *self->pfr_reg = *self->pfr_shadow;
    gpio_unlock(self->lock);
}

/* @k10d clear_flag3_with_notify @ 0x10439a66
 * name: verified (GpioPinDriver::set_gpio_mode — clear pin bit in PFR shadow + MMIO)
 * unit: hardware
 * @end */
void gpio_pin_driver_set_gpio_mode(GpioPinDriver *self)
{
    gpio_lock(self->lock);
    *self->pfr_shadow = (uint8_t)(*self->pfr_shadow & (uint8_t)(self->bit_mask ^ 0xffU));
    *self->pfr_reg = *self->pfr_shadow;
    gpio_unlock(self->lock);
}

/* @k10d set_flag3_with_notify @ 0x10439aba
 * name: verified (GpioPinDriver::set_periph_mode — set pin bit in PFR shadow + MMIO)
 * unit: hardware
 * @end */
void gpio_pin_driver_set_periph_mode(GpioPinDriver *self)
{
    gpio_lock(self->lock);
    *self->pfr_shadow = (uint8_t)(*self->pfr_shadow | self->bit_mask);
    *self->pfr_reg = *self->pfr_shadow;
    gpio_unlock(self->lock);
}

/* @k10d alloc_and_zero_32_bytes @ 0x10439b30
 * name: verified (GpioPinConfig constructor; zero-initializes 0x20 B config)
 * unit: hardware
 * @end */
void gpio_pin_config_new(GpioPinConfig *cfg)
{
    if ((cfg != (GpioPinConfig *)0) ||
        (cfg = (GpioPinConfig *)heap_alloc((void *)sizeof(GpioPinConfig)),
         cfg != (GpioPinConfig *)0)) {
        cfg->pdr_reg = (volatile uint8_t *)0;
        cfg->ddr_reg = (volatile uint8_t *)0;
        cfg->pfr_reg = (volatile uint8_t *)0;
        cfg->bit_mask = 0U;
        cfg->service_id = 0U;
        cfg->lock = (cls_105a2be0 *)0;
        cfg->ddr_shadow = (uint8_t *)0;
        cfg->pfr_shadow = (uint8_t *)0;
    }
}

/* @k10d free_heap_block_if_flagged_10439b6a @ 0x10439b6a
 * name: verified (GpioPinConfig deleting destructor)
 * unit: hardware
 * @end */
void gpio_pin_config_delete(GpioPinConfig *cfg, uint32_t flags)
{
    if ((cfg != (GpioPinConfig *)0) && ((flags & 1U) != 0U)) {
        heap_free((void *)cfg);
    }
}
