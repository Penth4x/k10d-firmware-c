/* Target #99 Phase B: BaseTimerChannel (cls_105a04cc, 0x28 B, inherits TimerDriverBase).
 * 0x1043bc1e..0x1043c1b4 (46 methods) — Fujitsu FR30 on-chip 16-bit base reload timer
 * channels (MMIO 0x50..0x5e, services 0x8a..0x8b, IRQs 9..10).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"
#include "gpio_pin_driver.h"
#include "base_timer_channel.h"

static inline void base_timer_vcall_stop(BaseTimerChannel *self)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)self->base.base.base.vtable;
    vt[5].fn((int)(uintptr_t)self + (int)vt[5].adj);
}

/* @k10d cls_105a04cc_new @ 0x1043bc1e
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x105a04cc; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class BaseTimerChannel (vtable 0x105a04cc, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises TimerDriverBase and MMIO/GPIO pointers from cfg.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x105a04cc; returns param_1
 * @end */
BaseTimerChannel *base_timer_channel_new(BaseTimerChannel *self, const BaseTimerChannelConfig *cfg)
{
    if ((self != (BaseTimerChannel *)0) ||
        (self = (BaseTimerChannel *)heap_alloc((void *)sizeof(BaseTimerChannel)), self != (BaseTimerChannel *)0)) {
        timer_driver_base_new(&self->base);
        self->base.base.base.vtable = 0x105a04ccU/*ROM*/;
        self->base.base.irq_slot.vtable = 0x105a054cU/*ROM*/;
        self->pin_a = (GpioPinDriver *)(uintptr_t)cfg->pin_a;
        self->pin_b = (GpioPinDriver *)(uintptr_t)cfg->pin_b;
        self->tmcsr_reg = (volatile uint16_t *)(uintptr_t)cfg->tmcsr_addr;
        self->tmrlr_reg = (volatile uint16_t *)(uintptr_t)cfg->tmrlr_addr;
        self->tmr_reg = (volatile uint16_t *)(uintptr_t)cfg->tmr_addr;
        self->aux_reg = (volatile uint16_t *)(uintptr_t)cfg->aux_addr;
        irq_source_driver_base_register_service(&self->base.base, (uint32_t)cfg->service_id);
        irq_source_driver_base_bind_irq(&self->base.base, cfg->irq_num);
    }
    return self;
}

/* @k10d cls_105a04cc_delete @ 0x1043bcaa
 * name: verified (structural evidence: stores vtable 0x105a04cc to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class BaseTimerChannel (vtable 0x105a04cc): resets the vtables,
 *   destroys TimerDriverBase, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a04cc to *this; heap_free(this) under (param_2 & 1)
 * @end */
void base_timer_channel_delete(BaseTimerChannel *self, uint32_t flags)
{
    if (self != (BaseTimerChannel *)0) {
        self->base.base.base.vtable = 0x105a04ccU/*ROM*/;
        self->base.base.irq_slot.vtable = 0x105a054cU/*ROM*/;
        timer_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d return_constant_one_1043bcec @ 0x1043bcec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t base_timer_channel_init(void)
{
    return 1U;
}

/* @k10d invoke_virtual_slot_5_on_subobject @ 0x1043bcf0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t base_timer_channel_start(BaseTimerChannel *self)
{
    base_timer_vcall_stop(self);
    return 1U;
}

/* @k10d empty_stub_1043bd0c @ 0x1043bd0c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after invoke_virtual_slot_5_on_subobject 0x1043bcf0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t base_timer_channel_stop_noop(uint32_t arg)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return arg;
}

/* @k10d cpucom_rx_isr_method @ 0x1043bd0e
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_rx_handler_and_clear_status)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 on the object's IrqSourceSlot sub-object at offset 8, then clears
 *   the timer underflow & IRQ status bits in TMCSR.
 * @end */
uint32_t base_timer_channel_irq_handler(BaseTimerChannel *self, uint32_t irq_arg)
{
    uint32_t ret;

    ret = irq_source_slot_dispatch(&self->base.base.irq_slot, irq_arg);
    base_timer_channel_clear_uf_and_irq_bits(self);
    return ret;
}

/* @k10d clear_word_at_offset_0x18 @ 0x1043bd2c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_stop(BaseTimerChannel *self)
{
    *self->tmcsr_reg = 0U;
}

/* @k10d cpucom_sci_seek_cmd @ 0x1043bd36
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed send_scaled_value_if_below_limit)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Blocking microsecond delay using 16-bit base timer (33 ticks/us, max 0x7c1 us).
 * @end */
bool base_timer_channel_delay_us(BaseTimerChannel *self, uint32_t us)
{
    if (us < 0x7c2U) {
        base_timer_vcall_stop(self);
        base_timer_channel_poll_delay(self, (uint16_t)((int16_t)us * 0x21 - 1), 0U);
    }
    return us < 0x7c2U;
}

/* @k10d dispatch_virtual_and_call_helper @ 0x1043bd74
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Blocking millisecond delay using 16-bit base timer (1031 ticks/ms, prescaler 0xa00, max 0x3f ms).
 * @end */
bool base_timer_channel_delay_ms(BaseTimerChannel *self, uint32_t ms)
{
    if (ms < 0x40U) {
        base_timer_vcall_stop(self);
        base_timer_channel_poll_delay(self, (uint16_t)((int16_t)ms * 0x407 - 1), 0xa00U);
    }
    return ms < 0x40U;
}

/* @k10d configure_object_if_below_threshold @ 0x1043bdb4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
bool base_timer_channel_start_us(BaseTimerChannel *self, uint32_t us, uint32_t irq_en, uint32_t reload_mode)
{
    if (us < 0x7c2U) {
        base_timer_vcall_stop(self);
        *self->tmrlr_reg = (uint16_t)((int16_t)((int)((us & 0xffffU) * 0x42U) >> 1) - 1);
        base_timer_channel_set_reload_bit(self, (int)reload_mode);
        base_timer_channel_set_mode_bits(self, 0U);
        base_timer_channel_set_prescaler_bits(self, 0U);
        base_timer_channel_set_cnte_bit(self, 1);
        base_timer_channel_set_irq_enable(self, (int)irq_en);
        base_timer_channel_set_trg_bit(self, 1);
    }
    return us < 0x7c2U;
}

/* @k10d configure_object_with_six_params @ 0x1043be16
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Starts the 16-bit base timer in millisecond mode (1031 ticks/ms, prescaler 0xa00, max 0x3f ms).
 * @end */
bool base_timer_channel_start_ms(BaseTimerChannel *self, uint32_t ms, uint32_t irq_en, uint32_t reload_mode)
{
    if (ms < 0x40U) {
        base_timer_vcall_stop(self);
        *self->tmrlr_reg = (uint16_t)((int16_t)ms * 0x407 - 1);
        base_timer_channel_set_reload_bit(self, (int)reload_mode);
        base_timer_channel_set_mode_bits(self, 0U);
        base_timer_channel_set_prescaler_bits(self, 0xa00U);
        base_timer_channel_set_cnte_bit(self, 1);
        base_timer_channel_set_irq_enable(self, (int)irq_en);
        base_timer_channel_set_trg_bit(self, 1);
    }
    return ms < 0x40U;
}

/* @k10d call_single_helper_1043be78 @ 0x1043be78
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Tests the timer underflow flag bit (bit 2 of TMCSR).
 * @end */
bool base_timer_channel_is_underflow(BaseTimerChannel *self)
{
    return base_timer_channel_test_uf_bit(self);
}

/* @k10d call_helper_and_return_one_1043be80 @ 0x1043be80
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t base_timer_channel_clear_underflow(BaseTimerChannel *self)
{
    base_timer_channel_clear_uf_bit(self);
    return 1U;
}

/* @k10d call_helper_with_zero_arg_1043be8a @ 0x1043be8a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Disables timer counting (CNTE=0) and returns 1.
 * @end */
uint32_t base_timer_channel_disable_irq(BaseTimerChannel *self)
{
    base_timer_channel_set_cnte_bit(self, 0);
    return 1U;
}

/* @k10d return_constant_0x3f @ 0x1043be96
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t base_timer_channel_get_max_ms(void)
{
    return 0x3fU;
}

/* @k10d return_0x7c1_stub_1043be9a @ 0x1043be9a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_constant_0x3f 0x1043be96)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t base_timer_channel_get_max_us(void)
{
    return 0x7c1U;
}

/* @k10d call_helper_with_fixed_0x1000 @ 0x1043bea0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_start_ext_mode_1(BaseTimerChannel *self, uint16_t reload_val, uint32_t irq_en, uint8_t reload_mode)
{
    base_timer_channel_configure_ext_clock(self, reload_val, 0x1000U, irq_en, reload_mode);
}

/* @k10d call_helper_with_fixed_0x2000 @ 0x1043beb8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Configures base timer with external clock edge mode 0x2000.
 * @end */
void base_timer_channel_start_ext_mode_2(BaseTimerChannel *self, uint16_t reload_val, uint32_t irq_en, uint8_t reload_mode)
{
    base_timer_channel_configure_ext_clock(self, reload_val, 0x2000U, irq_en, reload_mode);
}

/* @k10d call_helper_with_fixed_0x3000 @ 0x1043bed0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Configures base timer with external clock edge mode 0x3000.
 * @end */
void base_timer_channel_start_ext_mode_3(BaseTimerChannel *self, uint16_t reload_val, uint32_t irq_en, uint8_t reload_mode)
{
    base_timer_channel_configure_ext_clock(self, reload_val, 0x3000U, irq_en, reload_mode);
}

/* @k10d dispatch_virtual_slot_12 @ 0x1043bef0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_vcall_disable_irq(BaseTimerChannel *self)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)self->base.base.base.vtable;
    vt[12].fn((int)(uintptr_t)self + (int)vt[12].adj);
}

/* @k10d free_pointer_at_offset_0x10_1043bf0a @ 0x1043bf0a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_pin_a_clear_data(BaseTimerChannel *self)
{
    if (self->pin_a != (GpioPinDriver *)0) {
        gpio_pin_driver_clear_data(self->pin_a);
    }
}

/* @k10d free_object_field_pointer_1043bf20 @ 0x1043bf20
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_pin_a_set_data(BaseTimerChannel *self)
{
    if (self->pin_a != (GpioPinDriver *)0) {
        gpio_pin_driver_set_data(self->pin_a);
    }
}

/* @k10d free_object_field_pointer_1043bf36 @ 0x1043bf36
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_pin_a_set_input(BaseTimerChannel *self)
{
    if (self->pin_a != (GpioPinDriver *)0) {
        gpio_pin_driver_set_input(self->pin_a);
    }
}

/* @k10d free_object_at_offset_0x10 @ 0x1043bf4c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_pin_a_set_output(BaseTimerChannel *self)
{
    if (self->pin_a != (GpioPinDriver *)0) {
        gpio_pin_driver_set_output(self->pin_a);
    }
}

/* @k10d free_object_at_offset_0x14_1043bf62 @ 0x1043bf62
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_pin_b_clear_data(BaseTimerChannel *self)
{
    if (self->pin_b != (GpioPinDriver *)0) {
        gpio_pin_driver_clear_data(self->pin_b);
    }
}

/* @k10d free_object_field_at_offset_0x14_1043bf78 @ 0x1043bf78
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_pin_b_set_data(BaseTimerChannel *self)
{
    if (self->pin_b != (GpioPinDriver *)0) {
        gpio_pin_driver_set_data(self->pin_b);
    }
}

/* @k10d free_object_at_offset_0x14_1043bf8e @ 0x1043bf8e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_pin_b_set_input(BaseTimerChannel *self)
{
    if (self->pin_b != (GpioPinDriver *)0) {
        gpio_pin_driver_set_input(self->pin_b);
    }
}

/* @k10d free_object_field_at_offset_0x14_1043bfa4 @ 0x1043bfa4
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_pin_b_set_output(BaseTimerChannel *self)
{
    if (self->pin_b != (GpioPinDriver *)0) {
        gpio_pin_driver_set_output(self->pin_b);
    }
}

/* @k10d release_object_at_offset_0x14_1043bfba @ 0x1043bfba
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_pin_b_set_gpio_mode(BaseTimerChannel *self)
{
    if (self->pin_b != (GpioPinDriver *)0) {
        gpio_pin_driver_set_gpio_mode(self->pin_b);
    }
}

/* @k10d release_object_at_offset_0x14_1043bfd0 @ 0x1043bfd0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_pin_b_set_periph_mode(BaseTimerChannel *self)
{
    if (self->pin_b != (GpioPinDriver *)0) {
        gpio_pin_driver_set_periph_mode(self->pin_b);
    }
}

/* @k10d set_flag_with_fixed_length @ 0x1043bfe6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_set_reload_bit(BaseTimerChannel *self, int enable)
{
    uint16_t val = (enable != 0) ? 0x10U : 0U;
    base_timer_channel_update_tmcsr_bits(self, val, 0x10U);
}

/* @k10d call_helper_with_0xc000_1043bffa @ 0x1043bffa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_set_mode_bits(BaseTimerChannel *self, uint16_t mode_bits)
{
    base_timer_channel_update_tmcsr_bits(self, mode_bits, 0xc000U);
}

/* @k10d call_helper_with_0xe00 @ 0x1043c008
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_set_prescaler_bits(BaseTimerChannel *self, uint16_t prescaler_bits)
{
    base_timer_channel_update_tmcsr_bits(self, prescaler_bits, 0xe00U);
}

/* @k10d clear_or_set_flag_in_param1 @ 0x1043c016
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_set_irq_enable(BaseTimerChannel *self, int enable)
{
    if (enable == 0) {
        *self->tmcsr_reg = (uint16_t)(*self->tmcsr_reg & 0xff73U);
    } else {
        base_timer_channel_update_tmcsr_bits(self, 8U, 8U);
    }
}

/* @k10d set_flag_based_on_param_1043c03a @ 0x1043c03a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_set_outl_bit(BaseTimerChannel *self, int enable)
{
    uint16_t val = (enable != 0) ? 0x100U : 0U;
    base_timer_channel_update_tmcsr_bits(self, val, 0x100U);
}

/* @k10d set_flag_with_timeout @ 0x1043c054
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_set_oute_bit(BaseTimerChannel *self, int enable)
{
    uint16_t val = (enable != 0) ? 0x40U : 0U;
    base_timer_channel_update_tmcsr_bits(self, val, 0x40U);
}

/* @k10d call_helper_with_conditional_flag @ 0x1043c068
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_set_trge_bit(BaseTimerChannel *self, int enable)
{
    uint16_t val = (enable != 0) ? 0x20U : 0U;
    base_timer_channel_update_tmcsr_bits(self, val, 0x20U);
}

/* @k10d clear_bit_2_at_offset_0x18 @ 0x1043c07c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_clear_uf_bit(BaseTimerChannel *self)
{
    *self->tmcsr_reg = (uint16_t)(*self->tmcsr_reg & 0xfffbU);
}

/* @k10d sci_clear_status @ 0x1043c08c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed clear_status_bits_2_and_7)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_clear_uf_and_irq_bits(BaseTimerChannel *self)
{
    *self->tmcsr_reg = (uint16_t)(*self->tmcsr_reg & 0xff7bU);
}

/* @k10d set_flag_via_helper @ 0x1043c09e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_set_cnte_bit(BaseTimerChannel *self, int enable)
{
    uint16_t val = (enable != 0) ? 2U : 0U;
    base_timer_channel_update_tmcsr_bits(self, val, 2U);
}

/* @k10d set_flag_on_object_1043c0b2 @ 0x1043c0b2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_set_trg_bit(BaseTimerChannel *self, int enable)
{
    base_timer_channel_update_tmcsr_bits(self, (uint16_t)(enable != 0), 1U);
}

/* @k10d test_bit2_of_vtable_offset_0x18 @ 0x1043c0c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
bool base_timer_channel_test_uf_bit(BaseTimerChannel *self)
{
    return (*self->tmcsr_reg & 4U) != 0U;
}

/* @k10d call_helper_with_0x3000 @ 0x1043c0fe
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_set_ext_clk_bits(BaseTimerChannel *self, uint16_t clk_bits)
{
    base_timer_channel_update_tmcsr_bits(self, clk_bits, 0x3000U);
}

/* @k10d configure_object_with_seven_params_1043c10c @ 0x1043c10c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void base_timer_channel_configure_ext_clock(BaseTimerChannel *self, uint16_t reload_val,
                                            uint32_t clk_bits, uint32_t irq_en, uint8_t reload_mode)
{
    base_timer_vcall_stop(self);
    *self->tmrlr_reg = reload_val;
    base_timer_channel_set_prescaler_bits(self, 0xe00U);
    base_timer_channel_set_ext_clk_bits(self, (uint16_t)clk_bits);
    base_timer_channel_set_reload_bit(self, (int)reload_mode);
    base_timer_channel_set_mode_bits(self, 0U);
    base_timer_channel_set_cnte_bit(self, 1);
    base_timer_channel_set_irq_enable(self, (int)irq_en);
    base_timer_channel_set_trg_bit(self, 1);
}

/* @k10d wait_for_sci_transmit_complete @ 0x1043c166
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Starts one-shot 16-bit base timer with prescaler_bits and busy-waits until TMCSR UF bit (bit 2) sets.
 * @end */
void base_timer_channel_poll_delay(BaseTimerChannel *self, uint16_t reload_val, uint16_t prescaler_bits)
{
    uint16_t status;

    /* Bug #17 (d351): Stock FCC emitted a volatile 16-bit full-mask RMW
     * (lduh @r1, r0; and #0xffff0000, r0; or r6, r0; sth r0, @r1) before the write. */
    volatile uint16_t *ctrl = self->tmcsr_reg;
    (void)*ctrl;
    *ctrl = (uint16_t)(prescaler_bits | 2U);
    *self->tmrlr_reg = reload_val;
    base_timer_channel_update_tmcsr_bits(self, 1U, 1U);
    status = *ctrl;
    while ((status & 4U) == 0U) {
        status = *ctrl;
    }
    base_timer_channel_update_tmcsr_bits(self, 0U, 1U);
}

/* @k10d sci_strobe_ctrl @ 0x1043c1b4
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed strobe_control_bits)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Updates masked bits in 16-bit TMCSR while preserving write-1-to-keep bits 2 and 7 (0x84).
 * @end */
void base_timer_channel_update_tmcsr_bits(BaseTimerChannel *self, uint16_t val, uint16_t mask)
{
    uint16_t m = (uint16_t)(mask | 0x84U);
    *self->tmcsr_reg = (uint16_t)((*self->tmcsr_reg & (uint16_t)(m ^ 0xffffU)) | ((val | 0x84U) & m));
}
