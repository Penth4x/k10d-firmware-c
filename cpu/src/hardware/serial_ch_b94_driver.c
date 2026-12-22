/* Target #106 Phase B: SerialChB94Driver (cls_105a0b94, 0x40 B, 47 methods).
 * 0x10440ca6..0x10441684 — Fujitsu FR30 on-chip UART/serial channel driver.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "serial_baud_eeprom_drivers.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"
#include "gpio_pin_driver.h"
#include "serial_ch_b94_driver.h"

/* @k10d cls_105a0b94_new @ 0x10440ca6
 * name: verified (SerialChB94Driver ctor; 0x40 B, vtables 0x105a0b94 / 0x105a0bc4)
 * unit: hardware
 * @end */
SerialChB94Driver *serial_ch_b94_driver_new(SerialChB94Driver *self, const SerialChB94Config *cfg)
{
    if ((self != (SerialChB94Driver *)0) ||
        (self = (SerialChB94Driver *)heap_alloc((void *)sizeof(SerialChB94Driver)),
         self != (SerialChB94Driver *)0)) {
        irq_source_driver_base_new(&self->base);
        self->base.base.vtable = 0x105a0b94U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a0bc4U/*ROM*/;
        self->pin0 = cfg->pin0;
        self->pin1 = cfg->pin1;
        self->pin2 = cfg->pin2;
        self->baud_timer = cfg->baud_timer;
        self->reg_smr = cfg->reg_smr;
        self->reg_scr = cfg->reg_scr;
        self->reg_sidr = cfg->reg_sidr;
        self->reg_ssr = cfg->reg_ssr;
        self->reg_escr = cfg->reg_escr;
        self->tx_irq_id = cfg->tx_irq_id;
        self->rx_irq_id = cfg->rx_irq_id;
        self->baud_mode = 0U;
        self->rx_last_byte = 0U;
        irq_source_driver_base_register_service(&self->base, cfg->service_id);
        irq_source_driver_base_bind_irq(&self->base, self->tx_irq_id);
        irq_source_driver_base_bind_irq(&self->base, self->rx_irq_id);
    }
    return self;
}

/* @k10d cls_105a0b94_delete @ 0x10440d72
 * name: verified (SerialChB94Driver dtor; vtables 0x105a0b94 / 0x105a0bc4)
 * unit: hardware
 * @end */
void serial_ch_b94_driver_delete(SerialChB94Driver *self, uint flags)
{
    if (self != (SerialChB94Driver *)0) {
        self->base.base.vtable = 0x105a0b94U/*ROM*/;
        self->base.irq_slot.vtable = 0x105a0bc4U/*ROM*/;
        irq_source_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d dispatch_object_state_flags @ 0x10440db4
 * name: verified (SerialChB94Driver IRQ handler: check SSR bits and dispatch irq_slot)
 * unit: hardware
 * @end */
uint32_t serial_ch_b94_driver_on_irq(SerialChB94Driver *self, uint32_t irq_arg)
{
    uint8_t status;
    uint32_t ret = 0U;

    status = *self->reg_ssr;
    if (((status & 2U) != 0U) &&
        (ret = irq_source_slot_dispatch(&self->base.irq_slot, irq_arg), (status & 0xe0U) != 0U)) {
        serial_ch_b94_driver_clear_scr_bit2(self);
    }
    if (((status & 1U) != 0U) && ((status & 8U) != 0U)) {
        ret = irq_source_slot_dispatch(&self->base.irq_slot, irq_arg);
    }
    return ret;
}

/* @k10d init_struct_with_zeroed_fields @ 0x10440e42
 * name: verified (SerialChB94Driver reset UART registers and stop baud timer)
 * unit: hardware
 * @end */
void serial_ch_b94_driver_reset(SerialChB94Driver *self)
{
    *self->reg_scr = 0U;
    *self->reg_ssr = 0U;
    self->rx_last_byte = *self->reg_sidr;
    *self->reg_escr = 0U;
    *self->reg_smr = 0x30U;
    self->baud_mode = 0U;
    serial_baud_timer_stop((SerialBaudTimerDriver *)self->baud_timer);
}

/* @k10d FUN_10440eb0 @ 0x10440eb0
 * name: verified (SerialChB94Driver clear SCR bit 1 / RX disable)
 * unit: hardware
 * @end */
void serial_ch_b94_driver_rx_disable(SerialChB94Driver *self)
{
    *self->reg_scr = (uint8_t)(*self->reg_scr & 0xfdU);
}

/* @k10d FUN_10440ec0 @ 0x10440ec0
 * name: verified (SerialChB94Driver set SCR bit 1 / RX enable)
 * unit: hardware
 * @end */
void serial_ch_b94_driver_rx_enable(SerialChB94Driver *self)
{
    *self->reg_scr = (uint8_t)(*self->reg_scr | 2U);
}

/* @k10d FUN_10440f06 @ 0x10440f06
 * name: verified (SerialChB94Driver read SIDR byte)
 * unit: hardware
 * @end */
uint8_t serial_ch_b94_driver_read_data(const SerialChB94Driver *self)
{
    return *self->reg_sidr;
}

/* @k10d clear_bit_2_of_flag_at_offset_0x24 @ 0x10440f9e
 * name: verified (SerialChB94Driver clear SCR bit 2 / error clear)
 * unit: hardware
 * @end */
void serial_ch_b94_driver_clear_scr_bit2(SerialChB94Driver *self)
{
    *self->reg_scr = (uint8_t)(*self->reg_scr & 0xfbU);
}

/* @k10d init_object_with_mode_dispatch @ 0x10440ffe
 * name: verified (SerialChB94Driver configure UART mode and baud reload timer)
 * unit: hardware
 * @end */
void serial_ch_b94_driver_init_mode(SerialChB94Driver *self, uint baud_mode)
{
    uint div;

    *self->reg_scr = 0x10U;
    *self->reg_ssr = 0U;
    self->rx_last_byte = *self->reg_sidr;
    *self->reg_escr = 0U;
    serial_baud_timer_stop((SerialBaudTimerDriver *)self->baud_timer);
    self->baud_mode = (uint16_t)baud_mode;
    if (baud_mode == 1U) {
        *self->reg_smr = 0xb8U;
    } else {
        if (baud_mode < 2U) {
            div = 0U;
        } else {
            div = (baud_mode - 2U) & 0xffffU;
        }
        if ((div & 1U) == 0U) {
            serial_baud_timer_clear_prescale((SerialBaudTimerDriver *)self->baud_timer);
        } else {
            serial_baud_timer_set_prescale((SerialBaudTimerDriver *)self->baud_timer);
        }
        serial_baud_timer_set_reload((SerialBaudTimerDriver *)self->baud_timer, (uint16_t)(div >> 1));
        serial_baud_timer_start((SerialBaudTimerDriver *)self->baud_timer);
        *self->reg_smr = 0xb0U;
    }
}

/* @k10d init_object_with_mode_and_flags @ 0x104410a0
 * name: verified (SerialChB94Driver configure UART mode, baud timer, and SCR flags)
 * unit: hardware
 * @end */
void serial_ch_b94_driver_init_mode_flags(SerialChB94Driver *self, uint baud_mode,
                                          uint8_t scr_bit4, uint8_t scr_bit5,
                                          uint8_t scr_bits67)
{
    uint div;

    *self->reg_scr = 0U;
    *self->reg_ssr = 0U;
    self->rx_last_byte = *self->reg_sidr;
    *self->reg_escr = 0U;
    serial_baud_timer_stop((SerialBaudTimerDriver *)self->baud_timer);
    self->baud_mode = (uint16_t)baud_mode;
    if (baud_mode < 2U) {
        div = 0U;
    } else {
        div = (baud_mode - 2U) & 0xffffU;
    }
    if ((div & 1U) == 0U) {
        serial_baud_timer_clear_prescale((SerialBaudTimerDriver *)self->baud_timer);
    } else {
        serial_baud_timer_set_prescale((SerialBaudTimerDriver *)self->baud_timer);
    }
    serial_baud_timer_set_reload((SerialBaudTimerDriver *)self->baud_timer, (uint16_t)(div >> 1));
    serial_baud_timer_start((SerialBaudTimerDriver *)self->baud_timer);
    *self->reg_smr = 0x30U;
    *self->reg_scr = (uint8_t)((scr_bits67 & 0xc0U) | (scr_bit5 & 0x20U) | (scr_bit4 & 0x10U));
}

/* @k10d FUN_104411bc @ 0x104411bc
 * name: verified (SerialChB94Driver clear SSR bit 1)
 * unit: hardware
 * @end */
void serial_ch_b94_driver_ssr_clear_bit1(SerialChB94Driver *self)
{
    *self->reg_ssr = (uint8_t)(*self->reg_ssr & 0xfdU);
}

/* @k10d FUN_104411cc @ 0x104411cc
 * name: verified (SerialChB94Driver set SSR bit 1)
 * unit: hardware
 * @end */
void serial_ch_b94_driver_ssr_set_bit1(SerialChB94Driver *self)
{
    *self->reg_ssr = (uint8_t)(*self->reg_ssr | 2U);
}

/* ---- Pin 0 GPIO helpers ---- */

/* @k10d call_helper_on_field_at_offset_16 @ 0x10441226
 * name: verified (SerialChB94Driver pin0 set GPIO mode)
 * unit: hardware
 * @end */
void serial_ch_b94_pin0_set_gpio_mode(SerialChB94Driver *self)
{
    gpio_pin_driver_set_gpio_mode(self->pin0);
}

/* @k10d call_subroutine_on_field_16_10441238 @ 0x10441238
 * name: verified (SerialChB94Driver pin0 set peripheral mode)
 * unit: hardware
 * @end */
void serial_ch_b94_pin0_set_periph_mode(SerialChB94Driver *self)
{
    gpio_pin_driver_set_periph_mode(self->pin0);
}

/* @k10d call_subroutine_on_field_16_1044124a @ 0x1044124a
 * name: verified (SerialChB94Driver pin0 write data level)
 * unit: hardware
 * @end */
void serial_ch_b94_pin0_write_data(SerialChB94Driver *self, uint32_t level)
{
    gpio_pin_driver_write_data(self->pin0, level);
}

/* @k10d call_helper_on_field_16_1044125c @ 0x1044125c
 * name: verified (SerialChB94Driver pin0 clear data)
 * unit: hardware
 * @end */
void serial_ch_b94_pin0_clear_data(SerialChB94Driver *self)
{
    gpio_pin_driver_clear_data(self->pin0);
}

/* @k10d call_helper_on_field_16_1044126e @ 0x1044126e
 * name: verified (SerialChB94Driver pin0 set data)
 * unit: hardware
 * @end */
void serial_ch_b94_pin0_set_data(SerialChB94Driver *self)
{
    gpio_pin_driver_set_data(self->pin0);
}

/* @k10d call_helper_on_field_0x10_10441280 @ 0x10441280
 * name: verified (SerialChB94Driver pin0 is low)
 * unit: hardware
 * @end */
void serial_ch_b94_pin0_is_low(const SerialChB94Driver *self)
{
    gpio_pin_driver_is_low(self->pin0);
}

/* @k10d call_helper_on_field_16_10441292 @ 0x10441292
 * name: verified (SerialChB94Driver pin0 is high)
 * unit: hardware
 * @end */
void serial_ch_b94_pin0_is_high(const SerialChB94Driver *self)
{
    gpio_pin_driver_is_high(self->pin0);
}

/* @k10d call_helper_with_field_at_offset_0x10_104412a4 @ 0x104412a4
 * name: verified (SerialChB94Driver pin0 write direction)
 * unit: hardware
 * @end */
void serial_ch_b94_pin0_write_dir(SerialChB94Driver *self, uint32_t dir)
{
    gpio_pin_driver_write_dir(self->pin0, dir);
}

/* @k10d call_helper_on_field_16_104412b6 @ 0x104412b6
 * name: verified (SerialChB94Driver pin0 set input)
 * unit: hardware
 * @end */
void serial_ch_b94_pin0_set_input(SerialChB94Driver *self)
{
    gpio_pin_driver_set_input(self->pin0);
}

/* @k10d call_helper_on_field_16_104412c8 @ 0x104412c8
 * name: verified (SerialChB94Driver pin0 set output)
 * unit: hardware
 * @end */
void serial_ch_b94_pin0_set_output(SerialChB94Driver *self)
{
    gpio_pin_driver_set_output(self->pin0);
}

/* ---- Pin 1 GPIO helpers ---- */

/* @k10d call_subobject_at_offset_0x14_104412da @ 0x104412da
 * name: verified (SerialChB94Driver pin1 set GPIO mode)
 * unit: hardware
 * @end */
void serial_ch_b94_pin1_set_gpio_mode(SerialChB94Driver *self)
{
    gpio_pin_driver_set_gpio_mode(self->pin1);
}

/* @k10d call_subobject_at_offset_0x14_104412ec @ 0x104412ec
 * name: verified (SerialChB94Driver pin1 set peripheral mode)
 * unit: hardware
 * @end */
void serial_ch_b94_pin1_set_periph_mode(SerialChB94Driver *self)
{
    gpio_pin_driver_set_periph_mode(self->pin1);
}

/* @k10d call_subroutine_on_field_0x14_104412fe @ 0x104412fe
 * name: verified (SerialChB94Driver pin1 write data level)
 * unit: hardware
 * @end */
void serial_ch_b94_pin1_write_data(SerialChB94Driver *self, uint32_t level)
{
    gpio_pin_driver_write_data(self->pin1, level);
}

/* @k10d call_subroutine_on_field_0x14_10441310 @ 0x10441310
 * name: verified (SerialChB94Driver pin1 clear data)
 * unit: hardware
 * @end */
void serial_ch_b94_pin1_clear_data(SerialChB94Driver *self)
{
    gpio_pin_driver_clear_data(self->pin1);
}

/* @k10d call_subobject_at_offset_0x14_10441322 @ 0x10441322
 * name: verified (SerialChB94Driver pin1 set data)
 * unit: hardware
 * @end */
void serial_ch_b94_pin1_set_data(SerialChB94Driver *self)
{
    gpio_pin_driver_set_data(self->pin1);
}

/* @k10d call_subobject_at_offset_0x14_10441334 @ 0x10441334
 * name: verified (SerialChB94Driver pin1 is low)
 * unit: hardware
 * @end */
void serial_ch_b94_pin1_is_low(const SerialChB94Driver *self)
{
    gpio_pin_driver_is_low(self->pin1);
}

/* @k10d call_helper_on_field_0x14_10441346 @ 0x10441346
 * name: verified (SerialChB94Driver pin1 is high)
 * unit: hardware
 * @end */
void serial_ch_b94_pin1_is_high(const SerialChB94Driver *self)
{
    gpio_pin_driver_is_high(self->pin1);
}

/* @k10d call_helper_with_offset_0x14_10441358 @ 0x10441358
 * name: verified (SerialChB94Driver pin1 write direction)
 * unit: hardware
 * @end */
void serial_ch_b94_pin1_write_dir(SerialChB94Driver *self, uint32_t dir)
{
    gpio_pin_driver_write_dir(self->pin1, dir);
}

/* @k10d call_helper_on_object_field_1044136a @ 0x1044136a
 * name: verified (SerialChB94Driver pin1 set input)
 * unit: hardware
 * @end */
void serial_ch_b94_pin1_set_input(SerialChB94Driver *self)
{
    gpio_pin_driver_set_input(self->pin1);
}

/* @k10d call_subobject_at_offset_0x14_1044137c @ 0x1044137c
 * name: verified (SerialChB94Driver pin1 set output)
 * unit: hardware
 * @end */
void serial_ch_b94_pin1_set_output(SerialChB94Driver *self)
{
    gpio_pin_driver_set_output(self->pin1);
}

/* ---- Pin 2 GPIO helpers ---- */

/* @k10d release_object_at_offset_0x18_1044138e @ 0x1044138e
 * name: verified (SerialChB94Driver pin2 set GPIO mode)
 * unit: hardware
 * @end */
void serial_ch_b94_pin2_set_gpio_mode(SerialChB94Driver *self)
{
    gpio_pin_driver_set_gpio_mode(self->pin2);
}

/* @k10d call_subroutine_on_field_0x18_104413a0 @ 0x104413a0
 * name: verified (SerialChB94Driver pin2 set peripheral mode)
 * unit: hardware
 * @end */
void serial_ch_b94_pin2_set_periph_mode(SerialChB94Driver *self)
{
    gpio_pin_driver_set_periph_mode(self->pin2);
}

/* @k10d call_helper_with_offset_0x18_104413b2 @ 0x104413b2
 * name: verified (SerialChB94Driver pin2 write data level)
 * unit: hardware
 * @end */
void serial_ch_b94_pin2_write_data(SerialChB94Driver *self, uint32_t level)
{
    gpio_pin_driver_write_data(self->pin2, level);
}

/* @k10d call_helper_on_field_0x18_104413c4 @ 0x104413c4
 * name: verified (SerialChB94Driver pin2 clear data)
 * unit: hardware
 * @end */
void serial_ch_b94_pin2_clear_data(SerialChB94Driver *self)
{
    gpio_pin_driver_clear_data(self->pin2);
}

/* @k10d call_helper_on_field_0x18_104413d6 @ 0x104413d6
 * name: verified (SerialChB94Driver pin2 set data)
 * unit: hardware
 * @end */
void serial_ch_b94_pin2_set_data(SerialChB94Driver *self)
{
    gpio_pin_driver_set_data(self->pin2);
}

/* @k10d call_helper_on_field_0x18_104413e8 @ 0x104413e8
 * name: verified (SerialChB94Driver pin2 is low)
 * unit: hardware
 * @end */
void serial_ch_b94_pin2_is_low(const SerialChB94Driver *self)
{
    gpio_pin_driver_is_low(self->pin2);
}

/* @k10d call_helper_on_field_0x18_104413fa @ 0x104413fa
 * name: verified (SerialChB94Driver pin2 is high)
 * unit: hardware
 * @end */
void serial_ch_b94_pin2_is_high(const SerialChB94Driver *self)
{
    gpio_pin_driver_is_high(self->pin2);
}

/* @k10d call_helper_with_field_0x18 @ 0x1044140c
 * name: verified (SerialChB94Driver pin2 write direction)
 * unit: hardware
 * @end */
void serial_ch_b94_pin2_write_dir(SerialChB94Driver *self, uint32_t dir)
{
    gpio_pin_driver_write_dir(self->pin2, dir);
}

/* @k10d call_helper_on_field_0x18_1044141e @ 0x1044141e
 * name: verified (SerialChB94Driver pin2 set input)
 * unit: hardware
 * @end */
void serial_ch_b94_pin2_set_input(SerialChB94Driver *self)
{
    gpio_pin_driver_set_input(self->pin2);
}

/* @k10d call_subroutine_on_field_0x18_10441430 @ 0x10441430
 * name: verified (SerialChB94Driver pin2 set output)
 * unit: hardware
 * @end */
void serial_ch_b94_pin2_set_output(SerialChB94Driver *self)
{
    gpio_pin_driver_set_output(self->pin2);
}

/* ---- Config object & vtable slots ---- */

/* @k10d initialize_48_byte_struct @ 0x10441442
 * name: verified (SerialChB94Config ctor; 0x30 B zero-init)
 * unit: hardware
 * @end */
void serial_ch_b94_config_new(SerialChB94Config *cfg)
{
    if ((cfg != (SerialChB94Config *)0) ||
        (cfg = (SerialChB94Config *)heap_alloc((void *)sizeof(SerialChB94Config)),
         cfg != (SerialChB94Config *)0)) {
        cfg->pin0 = (GpioPinDriver *)0;
        cfg->pin1 = (GpioPinDriver *)0;
        cfg->pin2 = (GpioPinDriver *)0;
        cfg->baud_timer = (void *)0;
        cfg->reg_smr = (volatile uint8_t *)0;
        cfg->reg_scr = (volatile uint8_t *)0;
        cfg->reg_sidr = (volatile uint8_t *)0;
        cfg->reg_ssr = (volatile uint8_t *)0;
        cfg->reg_escr = (volatile uint8_t *)0;
        cfg->tx_irq_id = 0U;
        cfg->rx_irq_id = 0U;
        cfg->service_id = 0U;
    }
}

/* @k10d free_if_flag_set_1044148a @ 0x1044148a
 * name: verified (SerialChB94Config dtor; heap_free if flags & 1)
 * unit: hardware
 * @end */
void serial_ch_b94_config_delete(SerialChB94Config *cfg, uint flags)
{
    if ((cfg != (SerialChB94Config *)0) && ((flags & 1U) != 0U)) {
        heap_free((void *)cfg);
    }
}

/* @k10d return_constant_one_1044167c @ 0x1044167c
 * name: verified (SerialChB94Driver vslot ret 1 a)
 * unit: hardware
 * @end */
uint32_t serial_ch_b94_driver_vslot_ret1_a(void)
{
    return 1U;
}

/* @k10d return_constant_one_10441680 @ 0x10441680
 * name: verified (SerialChB94Driver vslot ret 1 b)
 * unit: hardware
 * @end */
uint32_t serial_ch_b94_driver_vslot_ret1_b(void)
{
    return 1U;
}

/* @k10d empty_stub_10441684 @ 0x10441684
 * name: verified (SerialChB94Driver vslot bare-ret nop)
 * unit: hardware
 * @end */
uint32_t serial_ch_b94_driver_vslot_nop(uint32_t arg)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return arg;
}
