/* Target #105 Phase B: SerialDev2Driver (cls_105a0a84, 0x44 B, 38 methods).

 * 0x1043fb06..0x1044014c — Two-wire / I2C serial peripheral controller (0x5c005000).

 * Trailing 3 stubs (0x10440c9c..0x10440ca4) belong to cls_105a0b94 and are kept verbatim.

 */

#include "frv_intrinsics.h"

#include "globals.h"

#include "funcs.h"

#include "serial_dev2_driver.h"



/* @k10d cls_105a0a84_new @ 0x1043fb06
 * name: verified (structural evidence: heap_alloc(0x44) when NULL; stores vtable 0x105a0a84; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a0a84 (vtable 0x105a0a84, 0x44 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x44) when NULL; stores vtable 0x105a0a84; returns param_1
 * @end */

SerialDev2Driver *serial_dev2_driver_new(SerialDev2Driver *self, const SerialDev2Config *cfg)
{
    int iVar2;

    if ((self != (SerialDev2Driver *)0x0) ||
        (self = (SerialDev2Driver *)heap_alloc((void *)sizeof(SerialDev2Driver)), self != (SerialDev2Driver *)0x0)) {
        irq_source_driver_base_new(&self->base);
        self->base.base.vtable = 0x105a0a84/*ROM*/;
        self->base.irq_slot.vtable = 0x105a0ab4/*ROM*/;
        self->pin0 = cfg->pin0;
        self->pin1 = cfg->pin1;
        self->irq_mux = cfg->irq_mux;
        self->ctrl_reg = cfg->ctrl_reg;
        self->status_reg = cfg->status_reg;
        self->reg_24 = cfg->reg_24;
        self->reg_28 = cfg->reg_28;
        self->reg_2c = cfg->reg_2c;
        self->reg_30 = cfg->reg_30;
        self->data_reg = cfg->data_reg;
        self->clock_ctrl_reg = cfg->clock_ctrl_reg;
        self->irq_channel = cfg->irq_channel;
        self->clock_div = 0x1f;
        irq_source_driver_base_register_service(&self->base, (int32_t)cfg->service_id);
        iVar2 = (int)self->irq_mux->irq_mux.vtable;
        (((vtbl_entry *)(uintptr_t)iVar2)[3].fn)(
            (int)(uintptr_t)&self->irq_mux->irq_mux + (int)((vtbl_entry *)(uintptr_t)iVar2)[3].adj,
            &self->base.irq_slot,
            self->irq_channel);
    }
    return self;
}

/* @k10d cls_105a0a84_delete @ 0x1043fbdc
 * name: verified (structural evidence: stores vtable 0x105a0a84 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a0a84 (vtable 0x105a0a84): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a0a84 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void serial_dev2_driver_delete(SerialDev2Driver *self, uint flags)
{
    if (self != (SerialDev2Driver *)0x0) {
        self->base.base.vtable = 0x105a0a84/*ROM*/;
        self->base.irq_slot.vtable = 0x105a0ab4/*ROM*/;
        irq_source_driver_base_delete(&self->base, 0);
        if ((flags & 1) != 0) {
            heap_free((void *)self);
        }
    }
    return;
}

/* @k10d call_virtual_slot_two_and_two_helpers @ 0x1043fc1e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 on an object field, then calls two unnamed helpers with the same
 *   object pointer.
 * summary:
 *   The function takes an object pointer in param_1, reads the vtable entry at offset 8
 *   (virtual slot 2) via irq_source_slot_dispatch and stores the result. It then calls
 *   serdev_clear_ready and clear_high_bit_at_offset_0x1c, both passing the original object
 *   pointer. The return value is the result of the virtual call. Without names for the two
 *   helper functions, the specific subsystem role cannot be determined.
 * @end */

uint32_t serial_dev2_driver_on_irq(SerialDev2Driver *self, uint32_t irq_arg)
{
    uint32_t uVar1;

    uVar1 = irq_source_slot_dispatch(&self->base.irq_slot, irq_arg);
    serial_dev2_clear_ready(self);
    serial_dev2_clear_ctrl_bit7(self);
    return uVar1;
}

/* @k10d initialize_struct_defaults_1043fc40 @ 0x1043fc40
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a fixed set of default values into a structure at offsets 0x1c through 0x40.
 * summary:
 *   The function takes a pointer to a data structure and initializes several fields with
 *   specific constants. It sets 16-bit fields at 0x28 to 0x3fff and 8-bit fields at 0x30,
 *   0x38, and 0x40 to 0x7f or 0x1f, while zeroing other fields. No callees are invoked, and
 *   the specific subsystem or meaning of these fields is not determinable from the code
 *   alone.
 * @end */

void serial_dev2_reset_regs(SerialDev2Driver *self)
{
    *self->ctrl_reg = 0;
    *self->reg_24 = 0;
    *self->reg_28 = 0x3fff;
    *self->reg_2c = 0;
    *self->reg_30 = 0x7f;
    *self->data_reg = 0;
    *self->clock_ctrl_reg = 0x1f;
    self->clock_div = 0x1f;
    return;
}

/* @k10d set_object_field_and_pointer @ 0x1043fc7c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls two initializers on an object, then stores a masked 5-bit value in a field and a
 *   dereferenced pointer field.
 * summary:
 *   The function takes an object pointer (param_1) and a byte (param_2). It calls
 *   call_subobject_method_1043fff2 and call_subobject_at_offset_0x14_10440082 with the
 *   object pointer. It then writes the lower 5 bits of param_2 to offset 0x40 of the object
 *   and to the memory location pointed to by the pointer stored at offset 0x38. The callees
 *   are not named, so their specific roles are unknown.
 * @end */

void serial_dev2_set_clock_div(SerialDev2Driver *self, uint8_t div)
{
    serial_dev2_pin0_set_periph_mode(self);
    serial_dev2_pin1_set_periph_mode(self);
    self->clock_div = div & 0x1f;
    *self->clock_ctrl_reg = div & 0x1f;
    return;
}

/* @k10d clear_bit_3_at_offset_0x38 @ 0x1043fca4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears bit 3 of the byte located at offset 0x38 in the structure pointed to by param_1.
 * summary:
 *   The function performs a read-modify-write operation on a single byte within a memory
 *   structure. It masks out bit 3 (value 0x20) using the constant 0xdf. No other side
 *   effects or callees are present.
 * @end */

void serial_dev2_disable_bus(SerialDev2Driver *self)
{
    *self->clock_ctrl_reg = *self->clock_ctrl_reg & 0xdf;
    return;
}

/* @k10d set_bit5_in_object_field @ 0x1043fcb4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sets bit 5 (0x20) of the byte at offset 0x38 in the object pointed to by param_1.
 * summary:
 *   The function performs a read-modify-write on a single byte located at offset 0x38
 *   within the structure passed in param_1. It ORs the value 0x20 into that byte,
 *   effectively setting bit 5. No other memory locations are accessed and no callees are
 *   invoked.
 * @end */

void serial_dev2_enable_bus(SerialDev2Driver *self)
{
    *self->clock_ctrl_reg = *self->clock_ctrl_reg | 0x20;
    return;
}

/* @k10d dev2_send @ 0x1043fcd4
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed set_byte_at_offset_0x34)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes the second argument to the memory location at offset 0x34 of the object pointed
 *   to by the first argument.
 * summary:
 *   The function performs a single 8-bit store to param_1 + 0x34 using param_2. No other
 *   memory accesses, calculations, or function calls are present. The role of the object
 *   and the specific meaning of the byte at offset 0x34 cannot be determined from the
 *   pseudocode alone.
 * @end */

void serial_dev2_send(SerialDev2Driver *self, uint8_t data)
{
    *self->data_reg = data;
    return;
}

/* @k10d serdev_clear_ready @ 0x1043fd14
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed clear_bit0_of_byte_at_offset_0x1c)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears bit 0 of the byte stored at offset 0x1c in the object pointed to by param_1.
 * summary:
 *   The function performs a single in-place bitwise AND with 0xfe on the byte located at
 *   param_1 + 0x1c, effectively clearing the least significant bit. It has no callees and
 *   no other side effects. The role of the object and the specific meaning of this bit are
 *   not determinable from the provided pseudocode and caller addresses alone.
 * @end */

void serial_dev2_clear_ready(SerialDev2Driver *self)
{
    *self->ctrl_reg = *self->ctrl_reg & 0xfe;
    return;
}

/* @k10d dev2_ready @ 0x1043fd24
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed test_bit0_of_ptr_at_offset_0x1c)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns true if bit 0 of the byte pointed to by *(param_1 + 0x1c) is set.
 * summary:
 *   The function dereferences the pointer stored at offset 0x1c of the object passed in
 *   param_1 and tests bit 0 of the resulting byte. It has no callees and performs no
 *   writes. The prior note suggesting this is an EEPROM ready poll at 0x5c005000 is not
 *   supported by the pseudocode, which uses an indirect pointer rather than a fixed MMIO
 *   address.
 * @end */

bool serial_dev2_ready(const SerialDev2Driver *self)
{
    return (*self->ctrl_reg & 1) != 0;
}

/* @k10d clear_high_bit_at_offset_0x1c @ 0x1043fd66
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void serial_dev2_clear_ctrl_bit7(SerialDev2Driver *self)
{
    *self->ctrl_reg = *self->ctrl_reg & 0x7f;
    return;
}

/* @k10d test_bit7_of_offset_0x1c @ 0x1043fd78
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool serial_dev2_is_ctrl_bit7_set(const SerialDev2Driver *self)
{
    return (*self->ctrl_reg & 0x80) != 0;
}

/* @k10d FUN_1043fd8a @ 0x1043fd8a
 * unit: 126_companion_spi_driver (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */

void serial_dev2_set_ctrl_bit5(SerialDev2Driver *self)
{
    *self->ctrl_reg = *self->ctrl_reg | 0x20;
    return;
}

/* @k10d set_bit4_in_object_field @ 0x1043fd98
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void serial_dev2_set_ctrl_bit4(SerialDev2Driver *self)
{
    *self->ctrl_reg = *self->ctrl_reg | 0x10;
    return;
}

/* @k10d clear_bit_at_offset_0x1c @ 0x1043fda6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears the second least significant bit of the byte at offset 0x1c in the object
 *   pointed to by param_1.
 * summary:
 *   The function performs a bitwise AND with 0xef on the byte located at param_1 + 0x1c.
 *   This operation specifically clears bit 1 (value 0x02) of that byte while leaving all
 *   other bits unchanged. No other memory locations are accessed and no functions are
 *   called.
 * @end */

void serial_dev2_clear_ctrl_bit4(SerialDev2Driver *self)
{
    *self->ctrl_reg = *self->ctrl_reg & 0xef;
    return;
}

/* @k10d set_bit3_in_object_field @ 0x1043fddc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void serial_dev2_set_ctrl_bit3(SerialDev2Driver *self)
{
    *self->ctrl_reg = *self->ctrl_reg | 8;
    return;
}

/* @k10d FUN_1043fdea @ 0x1043fdea
 * unit: 126_companion_spi_driver (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */

void serial_dev2_clear_ctrl_bit3(SerialDev2Driver *self)
{
    *self->ctrl_reg = *self->ctrl_reg & 0xf7;
    return;
}

/* @k10d check_flag_bit7_at_offset_0x20 @ 0x1043fe3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool serial_dev2_is_status_bit7_set(const SerialDev2Driver *self)
{
    return (*self->status_reg & 0x80) != 0;
}

/* @k10d check_flag_bit5_at_offset_0x20 @ 0x1043fe60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool serial_dev2_is_status_bit5_set(const SerialDev2Driver *self)
{
    return (*self->status_reg & 0x20) != 0;
}

/* @k10d check_flag_at_offset_0x20 @ 0x1043fe72
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns true if bit 4 of the byte at offset 0x20 in the object pointed to by param_1 is
 *   set.
 * summary:
 *   The function performs a single memory read from param_1 + 0x20 and tests bit 4 (mask
 *   0x10). It has no callees and no side effects. The specific meaning of the flag is not
 *   determinable from the pseudocode alone.
 * @end */

bool serial_dev2_is_status_bit4_set(const SerialDev2Driver *self)
{
    return (*self->status_reg & 0x10) != 0;
}

/* @k10d call_helper_on_field_0x10_1043ffe0 @ 0x1043ffe0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x10 of the object in param_1 to a single helper
 *   function.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes that value as the sole argument to
 *   clear_flag3_with_notify. It performs no other operations and returns void. The role of
 *   the callee and the object layout are unknown.
 * @end */

void serial_dev2_pin0_set_gpio_mode(SerialDev2Driver *self)
{
    gpio_pin_driver_set_gpio_mode(self->pin0);
    return;
}

/* @k10d call_subobject_method_1043fff2 @ 0x1043fff2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single function on the object pointer stored at offset 0x10 of the given
 *   structure.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes that pointer as the sole argument
 *   to set_flag3_with_notify. It acts as a thin wrapper or thunk around the callee. No
 *   other side effects, flags, or memory writes are visible in the pseudocode.
 * @end */

void serial_dev2_pin0_set_periph_mode(SerialDev2Driver *self)
{
    gpio_pin_driver_set_periph_mode(self->pin0);
    return;
}

/* @k10d call_helper_with_offset_0x10_10440004 @ 0x10440004
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the value at param_1+0x10 to a single helper function.
 * summary:
 *   The function dereferences the 4-byte value at offset 0x10 of the object pointed to by
 *   param_1 and passes it as the sole argument to set_bit_in_mmio_register. No other
 *   operations, side effects, or state modifications are visible in the pseudocode. The
 *   role of the callee and the object structure are unknown.
 * @end */

void serial_dev2_pin0_write_data(SerialDev2Driver *self, uint32_t level)
{
    gpio_pin_driver_write_data(self->pin0, level);
    return;
}

/* @k10d call_helper_on_field_at_offset_0x10 @ 0x10440016
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from param_1+0x10 and passes it to clear_flag_with_notify.
 * summary:
 *   The function dereferences the 4-byte value at offset 0x10 of the object pointed to by
 *   param_1 and forwards it as the sole argument to clear_flag_with_notify. No other
 *   operations, side effects, or state changes are visible in the pseudocode. The role of
 *   clear_flag_with_notify is unknown, so the camera subsystem cannot be determined.
 * @end */

void serial_dev2_pin0_clear_data(SerialDev2Driver *self)
{
    gpio_pin_driver_clear_data(self->pin0);
    return;
}

/* @k10d call_subroutine_on_field_16_10440028 @ 0x10440028
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the pointer at offset 0x10 of the object in param_1 and passes it to
 *   set_flag_with_notify.
 * summary:
 *   The function dereferences the 4-byte value at param_1 + 0x10 and forwards it as the
 *   sole argument to set_flag_with_notify. No other operations, side effects, or state
 *   changes are visible in the pseudocode. The role of set_flag_with_notify is unknown, so
 *   the specific subsystem cannot be determined.
 * @end */

void serial_dev2_pin0_set_data(SerialDev2Driver *self)
{
    gpio_pin_driver_set_data(self->pin0);
    return;
}

/* @k10d call_helper_with_field_at_offset_0x10_1044003a @ 0x1044003a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the 32-bit value at param_1+0x10 to set_bit_in_pointer_target and returns.
 * summary:
 *   A one-line wrapper that dereferences the field at offset 0x10 of the object pointed to
 *   by param_1 and forwards it as the sole argument to set_bit_in_pointer_target. No other
 *   side effects are visible in this function. The role of set_bit_in_pointer_target is
 *   unknown, so the camera subsystem cannot be inferred.
 * @end */

void serial_dev2_pin0_write_dir(SerialDev2Driver *self, uint32_t dir)
{
    gpio_pin_driver_write_dir(self->pin0, dir);
    return;
}

/* @k10d call_subroutine_on_field_16_1044004c @ 0x1044004c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x10 of the object to a single callee.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes that value as the sole argument to
 *   clear_flag2_with_notify. It performs no other operations and returns void. The role of
 *   the callee and the object layout are unknown.
 * @end */

void serial_dev2_pin0_set_input(SerialDev2Driver *self)
{
    gpio_pin_driver_set_input(self->pin0);
    return;
}

/* @k10d call_subroutine_on_field_16_1044005e @ 0x1044005e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x10 of the object to a single callee.
 * summary:
 *   The function dereferences param_1 + 0x10 and passes that value as the sole argument to
 *   set_flag2_with_notify. It performs no other operations and returns void. The role of
 *   the callee and the object layout are unknown.
 * @end */

void serial_dev2_pin0_set_output(SerialDev2Driver *self)
{
    gpio_pin_driver_set_output(self->pin0);
    return;
}

/* @k10d call_helper_on_field_0x14_10440070 @ 0x10440070
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x14 of the object in param_1 to a single helper
 *   function.
 * summary:
 *   The function dereferences param_1 + 0x14 and passes that value as the sole argument to
 *   clear_flag3_with_notify. It performs no other operations, checks, or state
 *   modifications. The role of the helper and the object field is not determinable from the
 *   provided information.
 * @end */

void serial_dev2_pin1_set_gpio_mode(SerialDev2Driver *self)
{
    gpio_pin_driver_set_gpio_mode(self->pin1);
    return;
}

/* @k10d call_subobject_at_offset_0x14_10440082 @ 0x10440082
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a function on the pointer stored at offset 0x14 of the object passed in
 *   param_1.
 * summary:
 *   The function dereferences the pointer at param_1 + 0x14 and passes it as the sole
 *   argument to set_flag3_with_notify. It acts as a thin wrapper or accessor that forwards
 *   a sub-object reference to a callee. No other state is modified or inspected within this
 *   function.
 * @end */

void serial_dev2_pin1_set_periph_mode(SerialDev2Driver *self)
{
    gpio_pin_driver_set_periph_mode(self->pin1);
    return;
}

/* @k10d call_helper_with_offset_0x14_10440094 @ 0x10440094
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the value at offset 0x14 of the object pointed to by param_1 to a single callee.
 * summary:
 *   The function dereferences param_1 + 0x14 and passes that 32-bit value as the sole
 *   argument to set_bit_in_mmio_register. It performs no other operations, has no visible
 *   side effects beyond the callee, and returns void. The role of the callee and the
 *   meaning of the offset are not determinable from the provided information.
 * @end */

void serial_dev2_pin1_write_data(SerialDev2Driver *self, uint32_t level)
{
    gpio_pin_driver_write_data(self->pin1, level);
    return;
}

/* @k10d call_helper_on_offset_0x14_104400a6 @ 0x104400a6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences the pointer at param_1+0x14 and passes it to clear_flag_with_notify.
 * summary:
 *   The function reads a pointer from offset 0x14 of the object pointed to by param_1 and
 *   forwards it as the sole argument to clear_flag_with_notify. No other operations, side
 *   effects, or state changes are visible in the pseudocode. The role of
 *   clear_flag_with_notify is unknown, so the specific subsystem cannot be determined.
 * @end */

void serial_dev2_pin1_clear_data(SerialDev2Driver *self)
{
    gpio_pin_driver_clear_data(self->pin1);
    return;
}

/* @k10d call_subobject_at_offset_0x14_104400b8 @ 0x104400b8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences the pointer at offset 0x14 of param_1 and passes it to
 *   set_flag_with_notify.
 * summary:
 *   The function reads a pointer from offset 0x14 of the object pointed to by param_1 and
 *   forwards it as the sole argument to set_flag_with_notify. No other operations, side
 *   effects, or state modifications are visible in the pseudocode. The role of
 *   set_flag_with_notify is unknown, so the specific subsystem cannot be determined.
 * @end */

void serial_dev2_pin1_set_data(SerialDev2Driver *self)
{
    gpio_pin_driver_set_data(self->pin1);
    return;
}

/* @k10d call_helper_with_offset_0x14_104400ca @ 0x104400ca
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the value at offset 0x14 of param_1 to a single helper function.
 * summary:
 *   The function dereferences param_1 + 0x14 and passes that 32-bit value as the sole
 *   argument to set_bit_in_pointer_target. It performs no other operations and returns
 *   void. The role of the callee and the meaning of the offset are unknown.
 * @end */

void serial_dev2_pin1_write_dir(SerialDev2Driver *self, uint32_t dir)
{
    gpio_pin_driver_write_dir(self->pin1, dir);
    return;
}

/* @k10d call_subobject_at_offset_0x14_104400dc @ 0x104400dc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences the pointer at offset 0x14 of param_1 and passes it to
 *   clear_flag2_with_notify.
 * summary:
 *   The function reads a pointer from the object at param_1 + 0x14 and invokes
 *   clear_flag2_with_notify with that pointer as its sole argument. No other operations or
 *   side effects are visible in the pseudocode. The role of clear_flag2_with_notify is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void serial_dev2_pin1_set_input(SerialDev2Driver *self)
{
    gpio_pin_driver_set_input(self->pin1);
    return;
}

/* @k10d call_subobject_at_offset_0x14_104400ee @ 0x104400ee
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dereferences the pointer at offset 0x14 of param_1 and passes it to
 *   set_flag2_with_notify.
 * summary:
 *   The function extracts a sub-object pointer from the structure at param_1 + 0x14 and
 *   forwards it as the sole argument to set_flag2_with_notify. No other operations, side
 *   effects, or state modifications are visible in the pseudocode. The role of
 *   set_flag2_with_notify is unknown, so the specific subsystem cannot be determined.
 * @end */

void serial_dev2_pin1_set_output(SerialDev2Driver *self)
{
    gpio_pin_driver_set_output(self->pin1);
    return;
}

/* @k10d alloc_and_zero_struct_10440100 @ 0x10440100
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x34-byte heap block (or uses a provided pointer) and zeroes all 13 words.
 * summary:
 *   Takes an optional pointer; if NULL it calls heap_alloc(0x34). On success it writes zero
 *   to the first 13 uint32 slots of the block. The caller is virtual method slot 2 of
 *   cls_105a0adc, suggesting this is a constructor or reset routine for a 52-byte object,
 *   but the specific camera subsystem is not identifiable from the code alone.
 * @end */

void serial_dev2_config_new(SerialDev2Config *cfg)
{
    uint32_t *w = (uint32_t *)(void *)cfg;

    if ((w != (uint32_t *)0x0) ||
        (w = (uint32_t *)heap_alloc((void *)sizeof(SerialDev2Config)), w != (uint32_t *)0x0)) {
        w[0] = 0; w[1] = 0; w[2] = 0; w[3] = 0;
        w[4] = 0; w[5] = 0; w[6] = 0; w[7] = 0;
        w[8] = 0; w[9] = 0; w[10] = 0; w[11] = 0;
        w[12] = 0;
    }
    return;
}

/* @k10d free_if_heap_flag_set_1044014c @ 0x1044014c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void serial_dev2_config_delete(SerialDev2Config *cfg, uint flags)
{
    if ((cfg != (SerialDev2Config *)0x0) && ((flags & 1) != 0)) {
        heap_free((void *)cfg);
    }
    return;
}

/* @k10d return_true_stub_10440c9c @ 0x10440c9c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a trivial stub that unconditionally returns 1. It is virtual method
 *   slot 2 of class cls_105a0b94, which derives from cls_1059e2e0. No side effects, memory
 *   accesses, or callees are present.
 * @end */

uint32_t return_true_stub_10440c9c(void)

{
  return 1;
}

/* @k10d return_constant_one_10440ca0 @ 0x10440ca0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_10440ca0(void)

{
  return 1;
}

/* @k10d empty_stub_10440ca4 @ 0x10440ca4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_constant_one_10440ca0 0x10440ca0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10440ca4(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
