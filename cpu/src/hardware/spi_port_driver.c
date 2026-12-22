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

/* @k10d invoke_object_method_at_offset_0x10_10440712 @ 0x10440712
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a function pointer stored at offset 0x10 of the object passed in param_1.
 * summary:
 *   The function dereferences param_1 + 0x10 to obtain a function pointer and invokes it
 *   with no arguments. The callee set_flag2_with_notify is not named, so the specific
 *   behavior is unknown. This is a simple trampoline or virtual-call wrapper.
 * @end */

void spi_port_driver_pin0_set_output(SpiPortDriver *self)
{
    gpio_pin_driver_set_output(self->pin0);
}

/* @k10d call_subobject_method_at_offset_0x14_10440724 @ 0x10440724
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void spi_port_driver_pin1_set_gpio_mode(SpiPortDriver *self)
{
    gpio_pin_driver_set_gpio_mode(self->pin1);
}

/* @k10d call_subobject_method_at_offset_0x14_10440736 @ 0x10440736
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences a pointer at offset 0x14 of param_1 and passes it to
 *   set_flag3_with_notify.
 * summary:
 *   The function extracts a pointer from offset 0x14 of the input structure and passes it
 *   as the sole argument to set_flag3_with_notify. It acts as a thin wrapper or accessor
 *   that forwards a specific member of the object to another routine. No other side effects
 *   or state modifications are visible in the pseudocode.
 * @end */

void spi_port_driver_pin1_set_periph_mode(SpiPortDriver *self)
{
    gpio_pin_driver_set_periph_mode(self->pin1);
}

/* @k10d call_subroutine_on_field_0x14_10440748 @ 0x10440748
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the 32-bit value at offset 0x14 of the object pointed to by param_1 to
 *   set_bit_in_mmio_register.
 * summary:
 *   The function dereferences param_1, reads the word at offset 0x14, and forwards it as
 *   the sole argument to set_bit_in_mmio_register. No other operations, side effects, or
 *   state modifications are visible in the pseudocode. The role of set_bit_in_mmio_register
 *   is unknown, so the camera subsystem cannot be determined.
 * @end */

void spi_port_driver_pin1_write_data(SpiPortDriver *self, uint32_t level)
{
    gpio_pin_driver_write_data(self->pin1, level);
}

/* @k10d call_helper_on_object_field_1044075a @ 0x1044075a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x14 of the given object to a single helper
 *   function.
 * summary:
 *   The function dereferences param_1 + 0x14 and passes that value as the sole argument to
 *   clear_flag_with_notify. It performs no other operations, so its behavior is entirely
 *   delegated to the callee. The role of the field at offset 0x14 and the callee are
 *   unknown.
 * @end */

void spi_port_driver_pin1_clear_data(SpiPortDriver *self)
{
    gpio_pin_driver_clear_data(self->pin1);
}

/* @k10d call_subobject_at_offset_0x14_1044076c @ 0x1044076c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences a pointer at offset 0x14 of the input object and passes it to a single-
 *   argument helper.
 * summary:
 *   The function reads the pointer stored at param_1 + 0x14 and forwards it as the sole
 *   argument to set_flag_with_notify. No other state is read or modified. The role of the
 *   sub-object and the callee is unknown, so the behavior is described mechanically.
 * @end */

void spi_port_driver_pin1_set_data(SpiPortDriver *self)
{
    gpio_pin_driver_set_data(self->pin1);
}

/* @k10d call_object_method_at_offset_0x14 @ 0x1044077e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void spi_port_driver_pin1_is_low(const SpiPortDriver *self)
{
    gpio_pin_driver_is_low(self->pin1);
}

/* @k10d call_subroutine_on_object_field @ 0x10440790
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single callee using the pointer stored at offset 0x14 of the object passed in
 *   param_1.
 * summary:
 *   The function dereferences param_1 + 0x14 and passes that value as the sole argument to
 *   test_flag_set. It performs no other operations, so it acts as a thin wrapper around
 *   that one call. The role of test_flag_set is unknown, so the camera subsystem cannot be
 *   inferred.
 * @end */

bool spi_port_driver_pin1_is_high(const SpiPortDriver *self)
{
    return gpio_pin_driver_is_high(self->pin1);
}

/* @k10d call_helper_with_offset_0x14_104407a2 @ 0x104407a2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the value at param_1+0x14 to a single helper function.
 * summary:
 *   The function dereferences the 4-byte field at offset 0x14 of the object pointed to by
 *   param_1 and passes it as the sole argument to set_bit_in_pointer_target. No other
 *   operations, side effects, or state modifications are visible in the pseudocode. The
 *   role of the callee and the object structure are unknown.
 * @end */

void spi_port_driver_pin1_write_dir(SpiPortDriver *self, uint32_t dir)
{
    gpio_pin_driver_write_dir(self->pin1, dir);
}

/* @k10d invoke_object_method_at_offset_0x14 @ 0x104407b4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a function pointer stored at offset 0x14 of the object passed in param_1.
 * summary:
 *   The function dereferences param_1 + 0x14 to obtain a function pointer and invokes it
 *   with no arguments. It acts as a thin wrapper or thunk around the callee at 0x10439938.
 *   The specific role of the object or the callee is not determinable from the provided
 *   pseudocode and unknown callee name.
 * @end */

void spi_port_driver_pin1_set_input(SpiPortDriver *self)
{
    gpio_pin_driver_set_input(self->pin1);
}

/* @k10d call_subobject_at_offset_0x14_104407c6 @ 0x104407c6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences the pointer at offset 0x14 of the object in param_1 and passes it to
 *   set_flag2_with_notify.
 * summary:
 *   The function performs a single indirect call. It loads the pointer stored at param_1 +
 *   0x14 and passes it as the sole argument to the callee set_flag2_with_notify. No other
 *   operations, side effects, or state modifications are visible in the pseudocode.
 * @end */

void spi_port_driver_pin1_set_output(SpiPortDriver *self)
{
    gpio_pin_driver_set_output(self->pin1);
}

/* @k10d call_subroutine_on_field_0x18_104407d8 @ 0x104407d8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences the pointer at offset 0x18 of the input object and passes it to a single
 *   callee.
 * summary:
 *   The function takes a single object pointer, loads the pointer stored at offset 0x18,
 *   and passes that value as the sole argument to clear_flag3_with_notify. It performs no
 *   other operations and returns void. The role of the callee and the object layout are not
 *   known from the provided information.
 * @end */

void spi_port_driver_pin2_set_gpio_mode(SpiPortDriver *self)
{
    gpio_pin_driver_set_gpio_mode(self->pin2);
}

/* @k10d call_helper_on_field_0x18_104407ea @ 0x104407ea
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer at offset 0x18 of param_1 to set_flag3_with_notify.
 * summary:
 *   This function dereferences param_1 at offset 0x18 and passes the resulting pointer as
 *   the sole argument to set_flag3_with_notify. It acts as a thin wrapper or thunk that
 *   forwards a specific member of a structure to a callee. No other operations or side
 *   effects are visible in the pseudocode.
 * @end */

void spi_port_driver_pin2_set_periph_mode(SpiPortDriver *self)
{
    gpio_pin_driver_set_periph_mode(self->pin2);
}

/* @k10d call_helper_on_field_0x18_104407fc @ 0x104407fc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the 32-bit value at offset 0x18 of the object pointed to by param_1 to
 *   set_bit_in_mmio_register.
 * summary:
 *   This is a one-line wrapper that dereferences param_1, reads the word at offset 0x18,
 *   and forwards it as the sole argument to set_bit_in_mmio_register. No other side effects
 *   or state changes are visible in this function. The role of set_bit_in_mmio_register is
 *   unknown, so the camera subsystem cannot be determined.
 * @end */

void spi_port_driver_pin2_write_data(SpiPortDriver *self, uint32_t level)
{
    gpio_pin_driver_write_data(self->pin2, level);
}

/* @k10d call_helper_on_field_0x18_1044080e @ 0x1044080e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x18 of param_1 to clear_flag_with_notify.
 * summary:
 *   The function dereferences param_1 + 0x18 and passes that value as the sole argument to
 *   clear_flag_with_notify. It performs no other operations and returns void. The role of
 *   clear_flag_with_notify is unknown, so the specific subsystem cannot be determined.
 * @end */

void spi_port_driver_pin2_clear_data(SpiPortDriver *self)
{
    gpio_pin_driver_clear_data(self->pin2);
}

/* @k10d invoke_object_method_at_offset_0x18_10440820 @ 0x10440820
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void spi_port_driver_pin2_set_data(SpiPortDriver *self)
{
    gpio_pin_driver_set_data(self->pin2);
}

/* @k10d call_subroutine_on_field_0x18_10440832 @ 0x10440832
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x18 of the object in param_1 to test_flag_clear.
 * summary:
 *   The function dereferences param_1 + 0x18 and passes that value as the sole argument to
 *   test_flag_clear. It performs no other operations, local variable manipulation, or
 *   return value handling. The role of the object and the callee is not determinable from
 *   the provided pseudocode and unknown callee name.
 * @end */

void spi_port_driver_pin2_is_low(const SpiPortDriver *self)
{
    gpio_pin_driver_is_low(self->pin2);
}

/* @k10d call_helper_on_field_0x18_10440844 @ 0x10440844
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x18 of the object in param_1 to test_flag_set.
 * summary:
 *   The function dereferences param_1 + 0x18 and passes that value as the sole argument to
 *   test_flag_set. No other operations, side effects, or state changes are visible in the
 *   pseudocode. The role of test_flag_set is unknown, so the specific subsystem cannot be
 *   determined.
 * @end */

void spi_port_driver_pin2_is_high(const SpiPortDriver *self)
{
    gpio_pin_driver_is_high(self->pin2);
}

/* @k10d call_helper_on_field_0x18_10440856 @ 0x10440856
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the 32-bit value at offset 0x18 of the object pointed to by param_1 to
 *   set_bit_in_pointer_target.
 * summary:
 *   The function dereferences param_1, reads the word at offset 0x18, and forwards it as
 *   the sole argument to set_bit_in_pointer_target. No other operations, side effects, or
 *   state changes are visible in the pseudocode. The role of set_bit_in_pointer_target is
 *   unknown, so the camera subsystem cannot be determined.
 * @end */

void spi_port_driver_pin2_write_dir(SpiPortDriver *self, uint32_t dir)
{
    gpio_pin_driver_write_dir(self->pin2, dir);
}

/* @k10d call_helper_on_field_0x18_10440868 @ 0x10440868
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x18 of the object in param_1 to
 *   clear_flag2_with_notify.
 * summary:
 *   The function dereferences param_1 + 0x18 and passes that value as the sole argument to
 *   clear_flag2_with_notify. No other operations, side effects, or state changes are
 *   visible in the pseudocode. The role of clear_flag2_with_notify is unknown, so the
 *   specific subsystem cannot be determined.
 * @end */

void spi_port_driver_pin2_set_input(SpiPortDriver *self)
{
    gpio_pin_driver_set_input(self->pin2);
}

/* @k10d invoke_object_method_at_offset_0x18_1044087a @ 0x1044087a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a function pointer stored at offset 0x18 of the object passed in param_1.
 * summary:
 *   The function dereferences param_1 + 0x18 and passes that value as an argument to
 *   set_flag2_with_notify. It acts as a thin wrapper or thunk around set_flag2_with_notify,
 *   specifically targeting a field at offset 0x18 of the input structure. No other side
 *   effects or register manipulations are visible.
 * @end */

void spi_port_driver_pin2_set_output(SpiPortDriver *self)
{
    gpio_pin_driver_set_output(self->pin2);
}

/* @k10d alloc_and_zero_struct_1044088c @ 0x1044088c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void spi_port_config_new(SpiPortConfig *cfg)
{
    uint32_t *w = (uint32_t *)(void *)cfg;

    if ((w != (uint32_t *)0x0) ||
        (w = (uint32_t *)heap_alloc((void *)sizeof(SpiPortConfig)), w != (uint32_t *)0x0)) {
        w[0] = 0; w[1] = 0; w[2] = 0; w[3] = 0;
        w[4] = 0; w[5] = 0; w[6] = 0; w[7] = 0;
        w[8] = 0;
    }
}

/* @k10d free_heap_block_if_flagged_104408c8 @ 0x104408c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void spi_port_config_delete(SpiPortConfig *cfg, uint32_t flags)
{
    if ((cfg != (SpiPortConfig *)0x0) && ((flags & 1U) != 0U)) {
        heap_free((void *)cfg);
    }
}
