/* ---------------------------------------------------------------------------
 * spi_port_driver.c — SpiPortDriver (cls_105a0b0c, 0x34 B, 30 methods)
 * 0x1044035e..0x10440700 (Target #91 Phase B typed consolidation).
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "spi_port_driver.h"

/* @k10d return_one_stub_1044035e @ 0x1044035e
 * name: verified (SpiPortDriver vslot[2] init stub; returns 1)
 * unit: hardware
 * @end */
uint32_t spi_port_driver_init(void)
{
    return 1U;
}

/* @k10d return_one_stub_10440362 @ 0x10440362
 * name: verified (SpiPortDriver vslot[3] start stub; returns 1)
 * unit: hardware
 * @end */
uint32_t spi_port_driver_start(void)
{
    return 1U;
}

/* @k10d empty_stub_10440366 @ 0x10440366
 * name: verified (SpiPortDriver vslot[4] stop no-op; preserves r4 return)
 * unit: hardware
 * @end */
uint32_t spi_port_driver_stop_noop(uint32_t arg)
{
    return arg;
}

/* @k10d cls_105a0b0c_new @ 0x10440368
 * name: verified (SpiPortDriver constructor; 0x34 B, vtables 0x105a0b0c/0x105a0b3c)
 * unit: hardware
 * @end */
SpiPortDriver *spi_port_driver_new(SpiPortDriver *self, const SpiPortConfig *cfg)
{
    if ((self != (SpiPortDriver *)0) ||
        (self = (SpiPortDriver *)heap_alloc((void *)sizeof(SpiPortDriver)),
         self != (SpiPortDriver *)0)) {
        vtbl_entry *vt;

        irq_source_driver_base_new(&self->base);
        self->base.base.vtable = (uint32_t)(void *)0x105a0b0c/*ROM*/;
        self->base.irq_slot.vtable = (uint32_t)(void *)0x105a0b3c/*ROM*/;
        self->pin0 = cfg->pin0;
        self->pin1 = cfg->pin1;
        self->pin2 = cfg->pin2;
        self->irq_mux = cfg->irq_mux;
        self->ctrl_status_reg = cfg->ctrl_status_reg;
        self->data_reg = cfg->data_reg;
        self->baud_ctrl_reg = cfg->baud_ctrl_reg;
        self->irq_channel = cfg->irq_channel;
        self->mode = 0U;
        irq_source_driver_base_register_service(&self->base, (int32_t)cfg->service_id);

        vt = (vtbl_entry *)(uintptr_t)self->irq_mux->irq_mux.vtable;
        vt[3].fn((uint32_t)(uintptr_t)&self->irq_mux->irq_mux + (uint32_t)(int32_t)vt[3].adj,
                 &self->base.irq_slot,
                 self->irq_channel);
    }
    return self;
}

/* @k10d cls_105a0b0c_delete @ 0x1044041e
 * name: verified (SpiPortDriver deleting destructor)
 * unit: hardware
 * @end */
void spi_port_driver_delete(SpiPortDriver *self, uint32_t flags)
{
    if (self != (SpiPortDriver *)0) {
        self->base.base.vtable = (uint32_t)(void *)0x105a0b0c/*ROM*/;
        self->base.irq_slot.vtable = (uint32_t)(void *)0x105a0b3c/*ROM*/;
        irq_source_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d call_virtual_slot_two_then_helper_10440460 @ 0x10440460
 * name: verified (SpiPortDriver IRQ handler: dispatch IrqSourceSlot then clear RX flag)
 * unit: hardware
 * @end */
uint32_t spi_port_driver_on_irq(SpiPortDriver *self, uint32_t irq_arg)
{
    uint32_t ret = irq_source_slot_dispatch(&self->base.irq_slot, irq_arg);
    spi_port_driver_clear_rx_flag(self);
    return ret;
}

/* @k10d write_three_words_to_param @ 0x1044047e
 * name: verified (SpiPortDriver::reset_regs — ctrl_status=0x204, baud_ctrl=0x88, mode=0)
 * unit: hardware
 * @end */
void spi_port_driver_reset_regs(SpiPortDriver *self)
{
    *self->ctrl_status_reg = 0x0204U;
    *self->baud_ctrl_reg = 0x88U;
    self->mode = 0U;
}

/* @k10d update_status_word_bits_10440498 @ 0x10440498
 * name: verified (SpiPortDriver::configure_mode — program ctrl_status and baud_ctrl bits)
 * unit: hardware
 * @end */
void spi_port_driver_configure_mode(SpiPortDriver *self, int mode)
{
    self->mode = (uint16_t)mode;
    *self->ctrl_status_reg = (uint16_t)((*self->ctrl_status_reg & 0x0004U) | 0x0200U);
    *self->ctrl_status_reg = (uint16_t)(*self->ctrl_status_reg | ((uint16_t)mode & 0xe000U));
    if (mode != 0xa000) {
        *self->ctrl_status_reg = (uint16_t)(*self->ctrl_status_reg | 0x0001U);
    }
    *self->baud_ctrl_reg = (uint8_t)(*self->baud_ctrl_reg | ((uint8_t)mode & 0x0fU));
    *self->baud_ctrl_reg = (uint8_t)(*self->baud_ctrl_reg | 0x80U);
}

/* @k10d spi_write_byte @ 0x104404f0
 * name: verified (SpiPortDriver::write_byte — write byte to serial data register)
 * unit: hardware
 * @end */
void spi_write_byte(SpiPortDriver *self, uint8_t value)
{
    *self->data_reg = value;
}

/* @k10d spi_read_byte @ 0x104404f8
 * name: verified (SpiPortDriver::read_byte — read byte from serial data register)
 * unit: hardware
 * @end */
uint8_t spi_read_byte(const SpiPortDriver *self)
{
    return *self->data_reg;
}

/* @k10d clear_bit_10_of_word_at_offset_0x20 @ 0x10440536
 * name: verified (SpiPortDriver::clear_rx_flag — clear bit 11 0x800 in ctrl_status_reg)
 * unit: hardware
 * @end */
void spi_port_driver_clear_rx_flag(SpiPortDriver *self)
{
    *self->ctrl_status_reg = (uint16_t)(*self->ctrl_status_reg & 0xf7ffU);
}

/* @k10d check_status_bit_0x800 @ 0x10440548
 * name: verified (SpiPortDriver::is_rx_ready — test bit 11 0x800 in ctrl_status_reg)
 * unit: hardware
 * @end */
bool spi_port_driver_is_rx_ready(const SpiPortDriver *self)
{
    return (*self->ctrl_status_reg & 0x0800U) != 0U;
}

/* @k10d gpio_dsp_ack_check @ 0x1044055c
 * name: verified (SpiPortDriver::is_tx_ready / ack_check — test bit 10 0x400 in ctrl_status_reg)
 * unit: hardware
 * @end */
bool gpio_dsp_ack_check(const SpiPortDriver *self)
{
    return (*self->ctrl_status_reg & 0x0400U) != 0U;
}

/* @k10d spi_start_xfer @ 0x10440570
 * name: verified (SpiPortDriver::start_xfer — clear bit 9, set bit 8 in ctrl_status_reg)
 * unit: hardware
 * @end */
void spi_start_xfer(SpiPortDriver *self)
{
    *self->ctrl_status_reg = (uint16_t)(*self->ctrl_status_reg & 0xfdffU);
    *self->ctrl_status_reg = (uint16_t)(*self->ctrl_status_reg | 0x0100U);
}

/* @k10d set_bit_9_in_word_at_offset_0x20 @ 0x1044058e
 * name: verified (SpiPortDriver::stop_xfer — clear bit 8, set bit 9 in ctrl_status_reg)
 * unit: hardware
 * @end */
void spi_port_driver_stop_xfer(SpiPortDriver *self)
{
    *self->ctrl_status_reg = (uint16_t)(*self->ctrl_status_reg & 0xfeffU);
    *self->ctrl_status_reg = (uint16_t)(*self->ctrl_status_reg | 0x0200U);
}

/* @k10d set_bit3_of_word_at_offset_0x20 @ 0x104405ac
 * name: verified (SpiPortDriver::set_bit_order — clear/set bit 3 in ctrl_status_reg)
 * unit: hardware
 * @end */
void spi_port_driver_set_bit_order(SpiPortDriver *self, int op)
{
    if (op == 0x20) {
        *self->ctrl_status_reg = (uint16_t)(*self->ctrl_status_reg & 0xfff7U);
    } else {
        *self->ctrl_status_reg = (uint16_t)(*self->ctrl_status_reg | 0x0008U);
    }
}

/* @k10d set_bit0_at_offset_0x20 @ 0x104405de
 * name: verified (SpiPortDriver::enable_clock — set bit 0 in ctrl_status_reg)
 * unit: hardware
 * @end */
void spi_port_driver_enable_clock(SpiPortDriver *self)
{
    *self->ctrl_status_reg = (uint16_t)(*self->ctrl_status_reg | 0x0001U);
}

/* @k10d clear_low_bit_at_offset_0x20 @ 0x104405ec
 * name: verified (SpiPortDriver::disable_clock — clear bit 0 in ctrl_status_reg)
 * unit: hardware
 * @end */
void spi_port_driver_disable_clock(SpiPortDriver *self)
{
    *self->ctrl_status_reg = (uint16_t)(*self->ctrl_status_reg & 0xfffeU);
}

/* @k10d clear_bit_2_of_word_at_offset_0x20 @ 0x104405fc
 * name: verified (SpiPortDriver::clear_ctrl_bit2 — clear bit 2 in ctrl_status_reg)
 * unit: hardware
 * @end */
void spi_port_driver_clear_ctrl_bit2(SpiPortDriver *self)
{
    *self->ctrl_status_reg = (uint16_t)(*self->ctrl_status_reg & 0xfffbU);
}

/* @k10d set_bit_2_in_word_at_offset_0x20 @ 0x1044060c
 * name: verified (SpiPortDriver::set_ctrl_bit2 — set bit 2 in ctrl_status_reg)
 * unit: hardware
 * @end */
void spi_port_driver_set_ctrl_bit2(SpiPortDriver *self)
{
    *self->ctrl_status_reg = (uint16_t)(*self->ctrl_status_reg | 0x0004U);
}

/* @k10d set_bit7_at_offset_0x28 @ 0x1044063e
 * name: verified (SpiPortDriver::enable_baud — set bit 7 in baud_ctrl_reg)
 * unit: hardware
 * @end */
void spi_port_driver_enable_baud(SpiPortDriver *self)
{
    *self->baud_ctrl_reg = (uint8_t)(*self->baud_ctrl_reg | 0x80U);
}

/* @k10d call_subroutine_on_field_0x10 @ 0x10440670
 * name: verified (SpiPortDriver::pin0_set_gpio_mode)
 * unit: hardware
 * @end */
void spi_port_driver_pin0_set_gpio_mode(SpiPortDriver *self)
{
    gpio_pin_driver_set_gpio_mode(self->pin0);
}

/* @k10d invoke_callback_at_offset_0x10 @ 0x10440682
 * name: verified (SpiPortDriver::pin0_set_periph_mode)
 * unit: hardware
 * @end */
void spi_port_driver_pin0_set_periph_mode(SpiPortDriver *self)
{
    gpio_pin_driver_set_periph_mode(self->pin0);
}

/* @k10d call_helper_on_field_16_10440694 @ 0x10440694
 * name: verified (SpiPortDriver::pin0_write_data)
 * unit: hardware
 * @end */
void spi_port_driver_pin0_write_data(SpiPortDriver *self, uint32_t level)
{
    gpio_pin_driver_write_data(self->pin0, (int)level);
}

/* @k10d call_helper_on_field_0x10_104406a6 @ 0x104406a6
 * name: verified (SpiPortDriver::pin0_clear_data)
 * unit: hardware
 * @end */
void spi_port_driver_pin0_clear_data(SpiPortDriver *self)
{
    gpio_pin_driver_clear_data(self->pin0);
}

/* @k10d invoke_object_method_at_offset_0x10_104406b8 @ 0x104406b8
 * name: verified (SpiPortDriver::pin0_set_data)
 * unit: hardware
 * @end */
void spi_port_driver_pin0_set_data(SpiPortDriver *self)
{
    gpio_pin_driver_set_data(self->pin0);
}

/* @k10d call_subroutine_on_field_16_104406ca @ 0x104406ca
 * name: verified (SpiPortDriver::pin0_is_low)
 * unit: hardware
 * @end */
void spi_port_driver_pin0_is_low(const SpiPortDriver *self)
{
    (void)gpio_pin_driver_is_low(self->pin0);
}

/* @k10d call_helper_on_field_16_104406dc @ 0x104406dc
 * name: verified (SpiPortDriver::pin0_is_high)
 * unit: hardware
 * @end */
void spi_port_driver_pin0_is_high(const SpiPortDriver *self)
{
    (void)gpio_pin_driver_is_high(self->pin0);
}

/* @k10d call_helper_with_offset_0x10_104406ee @ 0x104406ee
 * name: verified (SpiPortDriver::pin0_write_dir)
 * unit: hardware
 * @end */
void spi_port_driver_pin0_write_dir(SpiPortDriver *self, uint32_t dir)
{
    gpio_pin_driver_write_dir(self->pin0, (int)dir);
}

/* @k10d call_helper_on_offset_0x10 @ 0x10440700
 * name: verified (SpiPortDriver::pin0_set_input)
 * unit: hardware
 * @end */
void spi_port_driver_pin0_set_input(SpiPortDriver *self)
{
    gpio_pin_driver_set_input(self->pin0);
}
