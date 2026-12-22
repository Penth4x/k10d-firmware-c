/* ---------------------------------------------------------------------------
 * ext_irq_pin_driver.c — ExtIrqPinDriver (cls_105a0828, 0x12c B, 32 methods)
 * 0x1043d4cc..0x1043d8ee (Target #92 Phase B typed consolidation).
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ext_irq_pin_driver.h"

/* @k10d cls_105a0828_new @ 0x1043d4cc
 * name: verified (ExtIrqPinDriver constructor; 0x12c B, vtables 0x105a0828/0x105a08b8)
 * unit: hardware
 * @end */
ExtIrqPinDriver *ext_irq_pin_driver_new(ExtIrqPinDriver *self, const ExtIrqPinConfig *cfg)
{
    if ((self != (ExtIrqPinDriver *)0) ||
        (self = (ExtIrqPinDriver *)heap_alloc((void *)sizeof(ExtIrqPinDriver)),
         self != (ExtIrqPinDriver *)0)) {
        uint32_t bit_idx;
        uint8_t bit_mask;

        irq_mux_driver_base_new(&self->base);
        self->base.base.vtable = (uint32_t)(void *)0x105a0828/*ROM*/;
        self->base.irq_mux.vtable = (uint32_t)(void *)0x105a08b8/*ROM*/;
        self->pin = (GpioPinDriver *)0;
        self->elvr_reg = (volatile uint16_t *)0;
        self->enir_reg = (volatile uint8_t *)0;
        self->eirr_reg = (volatile uint8_t *)0;
        self->bit_index = 0U;
        self->elvr_shift = 0U;
        self->elvr_mask = 0U;
        self->enir_mask = 0U;
        self->eirr_mask = 0U;
        self->lock = (RtosMutex *)0;

        bit_idx = cfg->bit_index;
        self->bit_index = bit_idx;
        self->elvr_shift = bit_idx << 1;
        self->elvr_mask = (uint16_t)(3U << ((uint8_t)(bit_idx << 1) & 0x1fU));
        bit_mask = (uint8_t)(1U << ((uint8_t)bit_idx & 0x1fU));
        self->enir_mask = bit_mask;
        self->eirr_mask = bit_mask;
        self->elvr_reg = cfg->elvr_reg;
        self->enir_reg = cfg->enir_reg;
        self->eirr_reg = cfg->eirr_reg;
        self->pin = cfg->pin;
        irq_mux_driver_base_register_service(&self->base, (int32_t)cfg->service_id);
        irq_mux_driver_base_bind_irq(&self->base, cfg->irq_num);
        self->lock = cfg->lock;
    }
    return self;
}

/* @k10d cls_105a0828_delete @ 0x1043d5b0
 * name: verified (ExtIrqPinDriver deleting destructor)
 * unit: hardware
 * @end */
void ext_irq_pin_driver_delete(ExtIrqPinDriver *self, uint32_t flags)
{
    if (self != (ExtIrqPinDriver *)0) {
        self->base.base.vtable = (uint32_t)(void *)0x105a0828/*ROM*/;
        self->base.irq_mux.vtable = (uint32_t)(void *)0x105a08b8/*ROM*/;
        irq_mux_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d return_constant_one_1043d5f2 @ 0x1043d5f2
 * name: verified (ExtIrqPinDriver vslot[2] init stub; returns 1)
 * unit: hardware
 * @end */
uint32_t ext_irq_pin_driver_init(void)
{
    return 1U;
}

/* @k10d return_true_stub_1043d5f6 @ 0x1043d5f6
 * name: verified (ExtIrqPinDriver vslot[3] start stub; returns 1)
 * unit: hardware
 * @end */
uint32_t ext_irq_pin_driver_start(void)
{
    return 1U;
}

/* @k10d empty_stub_1043d5fa @ 0x1043d5fa
 * name: verified (ExtIrqPinDriver vslot[4] stop no-op; preserves r4 return)
 * unit: hardware
 * @end */
uint32_t ext_irq_pin_driver_stop_noop(uint32_t arg)
{
    return arg;
}

/* @k10d invoke_virtual_slot_then_helper @ 0x1043d5fc
 * name: verified (ExtIrqPinDriver IRQ handler: clear pending via vslot[16], broadcast IrqDispatcher)
 * unit: hardware
 * @end */
void ext_irq_pin_driver_on_irq(ExtIrqPinDriver *self, uint32_t irq_num, uint32_t irq_arg)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)self->base.base.vtable;
    vt[16].fn((uint32_t)(uintptr_t)self + (uint32_t)(int32_t)vt[16].adj, irq_num, irq_arg);
    irq_dispatcher_broadcast(&self->base.irq_mux, irq_num, irq_arg);
}

/* @k10d shift_and_call_helper @ 0x1043d62e
 * name: verified (ExtIrqPinDriver vslot[6] set_trigger — program 2-bit ELVR trigger mode)
 * unit: hardware
 * @end */
void ext_irq_pin_driver_set_trigger(ExtIrqPinDriver *self, int mode)
{
    ext_irq_pin_driver_update_elvr(
        self,
        (uint16_t)((uint16_t)(mode << ((uint8_t)self->elvr_shift & 0x1fU)) & self->elvr_mask),
        self->elvr_mask);
}

/* @k10d call_helper_with_shifted_byte_1043d646 @ 0x1043d646
 * name: verified (ExtIrqPinDriver vslot[7] set_trigger_low — ELVR mode 0)
 * unit: hardware
 * @end */
void ext_irq_pin_driver_set_trigger_low(ExtIrqPinDriver *self)
{
    ext_irq_pin_driver_update_elvr(
        self,
        (uint16_t)(0U << ((uint8_t)self->elvr_shift & 0x1fU)),
        self->elvr_mask);
}

/* @k10d call_helper_with_shifted_byte_1043d65e @ 0x1043d65e
 * name: verified (ExtIrqPinDriver vslot[8] set_trigger_high — ELVR mode 1)
 * unit: hardware
 * @end */
void ext_irq_pin_driver_set_trigger_high(ExtIrqPinDriver *self)
{
    ext_irq_pin_driver_update_elvr(
        self,
        (uint16_t)(1U << ((uint8_t)self->elvr_shift & 0x1fU)),
        self->elvr_mask);
}

/* @k10d call_helper_with_shifted_byte_1043d676 @ 0x1043d676
 * name: verified (ExtIrqPinDriver vslot[9] set_trigger_rising — ELVR mode 2)
 * unit: hardware
 * @end */
void ext_irq_pin_driver_set_trigger_rising(ExtIrqPinDriver *self)
{
    ext_irq_pin_driver_update_elvr(
        self,
        (uint16_t)(2U << ((uint8_t)self->elvr_shift & 0x1fU)),
        self->elvr_mask);
}

/* @k10d call_helper_with_shifted_byte_1043d68e @ 0x1043d68e
 * name: verified (ExtIrqPinDriver vslot[10] set_trigger_falling — ELVR mode 3)
 * unit: hardware
 * @end */
void ext_irq_pin_driver_set_trigger_falling(ExtIrqPinDriver *self)
{
    ext_irq_pin_driver_update_elvr(
        self,
        (uint16_t)(3U << ((uint8_t)self->elvr_shift & 0x1fU)),
        self->elvr_mask);
}

/* @k10d extract_field_from_status_word @ 0x1043d6a6
 * name: verified (ExtIrqPinDriver vslot[11] get_trigger — read 2-bit ELVR mode)
 * unit: hardware
 * @end */
uint32_t ext_irq_pin_driver_get_trigger(const ExtIrqPinDriver *self)
{
    uint32_t val = (uint32_t)ext_irq_pin_driver_read_elvr(self);
    return (uint32_t)((int32_t)(val & (uint32_t)self->elvr_mask) >> (self->elvr_shift & 0x1fU)) & 0xffffU;
}

/* @k10d call_helper_with_byte_at_offset_0x126 @ 0x1043d6c4
 * name: verified (ExtIrqPinDriver vslot[12] disable_irq — clear ENIR bit)
 * unit: hardware
 * @end */
void ext_irq_pin_driver_disable_irq(ExtIrqPinDriver *self)
{
    ext_irq_pin_driver_update_enir(self, 0U, self->enir_mask);
}

/* @k10d toggle_byte_and_call_helper @ 0x1043d6d4
 * name: verified (ExtIrqPinDriver vslot[13] enable_irq — optionally clear EIRR, set ENIR bit)
 * unit: hardware
 * @end */
void ext_irq_pin_driver_enable_irq(ExtIrqPinDriver *self, int clear_pending)
{
    if (clear_pending != 0) {
        *self->eirr_reg = (uint8_t)(self->eirr_mask ^ 0xffU);
    }
    ext_irq_pin_driver_update_enir(self, self->enir_mask, self->enir_mask);
}

/* @k10d invoke_virtual_slot_and_toggle_byte @ 0x1043d6fa
 * name: verified (ExtIrqPinDriver vslot[14] set_trigger_and_enable)
 * unit: hardware
 * @end */
void ext_irq_pin_driver_set_trigger_and_enable(ExtIrqPinDriver *self, uint32_t mode, int clear_pending)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)self->base.base.vtable;
    vt[6].fn((uint32_t)(uintptr_t)self + (uint32_t)(int32_t)vt[6].adj, mode, clear_pending);
    if (clear_pending != 0) {
        *self->eirr_reg = (uint8_t)(self->eirr_mask ^ 0xffU);
    }
    ext_irq_pin_driver_update_enir(self, self->enir_mask, self->enir_mask);
}

/* @k10d test_flag_against_byte_mask @ 0x1043d73c
 * name: verified (ExtIrqPinDriver vslot[15] is_irq_enabled — test ENIR bit)
 * unit: hardware
 * @end */
bool ext_irq_pin_driver_is_irq_enabled(const ExtIrqPinDriver *self)
{
    return (ext_irq_pin_driver_read_enir(self) & self->enir_mask) != 0U;
}

/* @k10d invert_byte_at_offset_0x127 @ 0x1043d758
 * name: verified (ExtIrqPinDriver vslot[16] clear_pending — write ~eirr_mask to EIRR)
 * unit: hardware
 * @end */
void ext_irq_pin_driver_clear_pending(ExtIrqPinDriver *self)
{
    *self->eirr_reg = (uint8_t)(self->eirr_mask ^ 0xffU);
}

/* @k10d FUN_1043d76c @ 0x1043d76c
 * name: verified (ExtIrqPinDriver vslot[17] is_pending — test EIRR bit)
 * unit: hardware
 * @end */
bool ext_irq_pin_driver_is_pending(const ExtIrqPinDriver *self)
{
    return (*self->eirr_reg & self->eirr_mask) != 0U;
}

/* @k10d free_pointer_at_offset_0x10c_1043d782 @ 0x1043d782
 * name: verified (ExtIrqPinDriver::pin_clear_data)
 * unit: hardware
 * @end */
void ext_irq_pin_driver_pin_clear_data(ExtIrqPinDriver *self)
{
    if (self->pin != (GpioPinDriver *)0) {
        gpio_pin_driver_clear_data(self->pin);
    }
}

/* @k10d free_pointer_at_offset_0x10c_1043d79a @ 0x1043d79a
 * name: verified (ExtIrqPinDriver::pin_set_data)
 * unit: hardware
 * @end */
void ext_irq_pin_driver_pin_set_data(ExtIrqPinDriver *self)
{
    if (self->pin != (GpioPinDriver *)0) {
        gpio_pin_driver_set_data(self->pin);
    }
}

/* @k10d clear_flag_if_active @ 0x1043d7b2
 * name: verified (ExtIrqPinDriver::pin_set_input)
 * unit: hardware
 * @end */
void ext_irq_pin_driver_pin_set_input(ExtIrqPinDriver *self)
{
    if (self->pin != (GpioPinDriver *)0) {
        gpio_pin_driver_set_input(self->pin);
    }
}

/* @k10d free_pointer_at_offset_0x10c_1043d7ca @ 0x1043d7ca
 * name: verified (ExtIrqPinDriver::pin_set_output)
 * unit: hardware
 * @end */
void ext_irq_pin_driver_pin_set_output(ExtIrqPinDriver *self)
{
    if (self->pin != (GpioPinDriver *)0) {
        gpio_pin_driver_set_output(self->pin);
    }
}

/* @k10d test_flag_clear_if_active @ 0x1043d7e2
 * name: verified (ExtIrqPinDriver::pin_is_low)
 * unit: hardware
 * @end */
bool ext_irq_pin_driver_pin_is_low(const ExtIrqPinDriver *self)
{
    if (self->pin == (GpioPinDriver *)0) {
        return false;
    }
    return gpio_pin_driver_is_low(self->pin);
}

/* @k10d test_flag_set_if_active @ 0x1043d800
 * name: verified (ExtIrqPinDriver::pin_is_high)
 * unit: hardware
 * @end */
bool ext_irq_pin_driver_pin_is_high(const ExtIrqPinDriver *self)
{
    if (self->pin == (GpioPinDriver *)0) {
        return false;
    }
    return gpio_pin_driver_is_high(self->pin);
}

/* @k10d call_helper_on_struct_field_1043d81e @ 0x1043d81e
 * name: verified (ExtIrqPinDriver::lock)
 * unit: hardware
 * @end */
void ext_irq_pin_driver_lock(ExtIrqPinDriver *self)
{
    rtos_mutex_lock(self->lock);
}

/* @k10d call_helper_on_struct_field_1043d832 @ 0x1043d832
 * name: verified (ExtIrqPinDriver::unlock)
 * unit: hardware
 * @end */
void ext_irq_pin_driver_unlock(ExtIrqPinDriver *self)
{
    rtos_mutex_unlock(self->lock);
}

/* @k10d update_flag_bits_in_object @ 0x1043d846
 * name: verified (ExtIrqPinDriver::update_elvr — mutex-guarded masked 16-bit ELVR RMW)
 * unit: hardware
 * @end */
void ext_irq_pin_driver_update_elvr(ExtIrqPinDriver *self, uint16_t value, uint16_t mask)
{
    ext_irq_pin_driver_lock(self);
    *self->elvr_reg = (uint16_t)((*self->elvr_reg & (uint16_t)(mask ^ 0xffffU)) | (value & mask));
    ext_irq_pin_driver_unlock(self);
}

/* @k10d read_offset_0x110 @ 0x1043d874
 * name: verified (ExtIrqPinDriver::read_elvr)
 * unit: hardware
 * @end */
uint16_t ext_irq_pin_driver_read_elvr(const ExtIrqPinDriver *self)
{
    return *self->elvr_reg;
}

/* @k10d update_byte_field_in_object @ 0x1043d87e
 * name: verified (ExtIrqPinDriver::update_enir — mutex-guarded masked 8-bit ENIR RMW)
 * unit: hardware
 * @end */
void ext_irq_pin_driver_update_enir(ExtIrqPinDriver *self, uint8_t value, uint8_t mask)
{
    ext_irq_pin_driver_lock(self);
    *self->enir_reg = (uint8_t)((*self->enir_reg & (uint8_t)(mask ^ 0xffU)) | (value & mask));
    ext_irq_pin_driver_unlock(self);
}

/* @k10d read_byte_at_offset_0x114 @ 0x1043d8aa
 * name: verified (ExtIrqPinDriver::read_enir)
 * unit: hardware
 * @end */
uint8_t ext_irq_pin_driver_read_enir(const ExtIrqPinDriver *self)
{
    return *self->enir_reg;
}

/* @k10d initialize_eight_word_struct @ 0x1043d8b4
 * name: verified (ExtIrqPinConfig ctor; zero-inits 0x20 B struct, allocs if NULL)
 * unit: hardware
 * @end */
void ext_irq_pin_config_new(ExtIrqPinConfig *cfg)
{
    if ((cfg != (ExtIrqPinConfig *)0) ||
        (cfg = (ExtIrqPinConfig *)heap_alloc((void *)sizeof(ExtIrqPinConfig)),
         cfg != (ExtIrqPinConfig *)0)) {
        cfg->pin = (GpioPinDriver *)0;
        cfg->elvr_reg = (volatile uint16_t *)0;
        cfg->enir_reg = (volatile uint8_t *)0;
        cfg->eirr_reg = (volatile uint8_t *)0;
        cfg->bit_index = 0U;
        cfg->service_id = 0U;
        cfg->irq_num = 0U;
        cfg->lock = (RtosMutex *)0;
    }
}

/* @k10d free_heap_block_if_flagged_1043d8ee @ 0x1043d8ee
 * name: verified (ExtIrqPinConfig dtor; frees when flags&1)
 * unit: hardware
 * @end */
void ext_irq_pin_config_delete(ExtIrqPinConfig *cfg, uint32_t flags)
{
    if ((cfg != (ExtIrqPinConfig *)0) && ((flags & 1U) != 0U)) {
        heap_free((void *)cfg);
    }
}
