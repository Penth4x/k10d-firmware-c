/* Target #97 Phase B: LcdTimingDriver (cls_105a1748) typed consolidation (46 -> 1).
 * 0x10445d6c..0x104464ba (0x40040000 LCD timing/sync MMIO) from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "lcd_timing_driver.h"

/* @k10d cls_105a1748_new @ 0x10445d6c
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a1748; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a1748 (vtable 0x105a1748, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105a1748; returns param_1
 * @end */

LcdTimingDriver *lcd_timing_driver_new(LcdTimingDriver *self)

{
  if ((self != (LcdTimingDriver *)0x0) ||
     (self = (LcdTimingDriver *)heap_alloc((void *)sizeof(LcdTimingDriver)), self != (LcdTimingDriver *)0x0)) {
    irq_source_driver_base_new(&self->base);
    self->base.base.vtable = 0x105a1748/*ROM*/;
    self->base.irq_slot.vtable = 0x105a1770/*ROM*/;
  }
  return self;
}

/* @k10d cls_105a1748_delete @ 0x10445dac
 * name: verified (structural evidence: stores vtable 0x105a1748 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a1748 (vtable 0x105a1748): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a1748 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void lcd_timing_driver_delete(LcdTimingDriver *self,uint32_t flags)

{
  if (self != (LcdTimingDriver *)0x0) {
    self->base.base.vtable = 0x105a1748/*ROM*/;
    self->base.irq_slot.vtable = 0x105a1770/*ROM*/;
    irq_source_driver_base_delete(&self->base,0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d return_true_stub_10445dee @ 0x10445dee
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is virtual method slot 2
 *   of class cls_105a1748. No side effects or callees are present.
 * @end */

uint32_t lcd_timing_driver_open(void)

{
  return 1;
}

/* @k10d return_constant_one_10445df2 @ 0x10445df2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t lcd_timing_driver_close(void)

{
  return 1;
}

/* @k10d empty_stub_10445df6 @ 0x10445df6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_constant_one_10445df2 0x10445df2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t lcd_timing_driver_irq_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d clear_four_status_flags @ 0x10445df8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void lcd_timing_soft_reset(uint32_t param_1)

{
  ushort uVar1;
  
  uVar1 = lcd_timing_read_reg_00();
  lcd_timing_write_reg_00(param_1,uVar1 | 0x8000);
  uVar1 = lcd_timing_read_reg_00();
  lcd_timing_write_reg_00(param_1,uVar1 & 0xff7f);
  uVar1 = lcd_timing_read_reg_00();
  lcd_timing_write_reg_00(param_1,uVar1 & 0xff3f);
  uVar1 = lcd_timing_read_reg_00();
  lcd_timing_write_reg_00(param_1,uVar1 & 0xfffc);
  return;
}

/* @k10d call_subroutine_with_zero @ 0x10445e4a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls write_high_bits_to_40040004 with the first argument and a zero second argument.
 * summary:
 *   This function is a thin wrapper that forwards its single parameter to
 *   write_high_bits_to_40040004, passing 0 as the second argument. It is invoked by several
 *   callers, including a virtual method slot 4 of class cls_105b3fbc. No other side effects
 *   or state changes are visible in the pseudocode.
 * @end */

void lcd_timing_disable_output(uint32_t value)

{
  // Forward the caller's value as the 1st arg (r4, untouched) and 0 as the 2nd arg
  // (r5, loaded in the call's delay slot); the callee's return value is discarded.
  lcd_timing_write_reg_04(value, 0);
  return;
}

/* @k10d call_helper_with_0x4000_10445e54 @ 0x10445e54
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Forwards its single argument to write_high_bits_to_40040004 with a second constant
 *   argument of 0x4000.
 * summary:
 *   One-line wrapper that calls write_high_bits_to_40040004(param_1, 0x4000). No local
 *   state is touched and no return value is used. The caller osd_display_driver_enable suggests
 *   a display-related context, but the callee's role is unknown, so the subsystem is not
 *   asserted.
 * @end */

void lcd_timing_enable_output(uint32_t param_1)

{
  lcd_timing_write_reg_04(param_1,0x4000);
  return;
}

/* @k10d write_fixed_values_to_register_block @ 0x10445e60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void lcd_timing_configure_mode_0(uint32_t param_1)

{
  lcd_timing_write_reg_02(param_1,0x8100);
  lcd_timing_write_reg_06(param_1,0x101);
  lcd_timing_write_reg_0a(param_1,0xdc10);
  lcd_timing_write_reg_0c(param_1,0xeb10);
  lcd_timing_write_reg_0e(param_1,0x7000);
  lcd_timing_write_reg_10(param_1,0xf010);
  lcd_timing_write_reg_12(param_1,0x7000);
  lcd_timing_write_reg_14(param_1,0xf010);
  lcd_timing_write_reg_16(param_1,0x24);
  lcd_timing_write_reg_18(param_1,0x392);
  lcd_timing_write_reg_1a(param_1,0);
  lcd_timing_write_reg_1b(param_1,0);
  lcd_timing_write_reg_28(param_1,0x106);
  lcd_timing_write_reg_2a(param_1,0x6b4);
  lcd_timing_write_reg_34(param_1,0x1c);
  lcd_timing_write_reg_36(param_1,0xf4);
  lcd_timing_write_reg_08(param_1,0);
  lcd_timing_write_reg_5e(param_1,0x1111);
  lcd_timing_write_reg_60(param_1,0xdc);
  lcd_timing_write_reg_20(param_1,0x100);
  lcd_timing_write_reg_22(param_1,1);
  lcd_timing_write_reg_24(param_1,0xc9);
  lcd_timing_write_reg_2c(param_1,4);
  lcd_timing_write_reg_2e(param_1,4);
  lcd_timing_write_reg_38(param_1,0x8000);
  lcd_timing_write_reg_3a(param_1,0xff00);
  lcd_timing_write_reg_3c(param_1,0x8000);
  lcd_timing_write_reg_3e(param_1,0xff00);
  lcd_timing_write_reg_40(param_1,0);
  lcd_timing_write_reg_42(param_1,0x8080);
  return;
}

/* @k10d write_fixed_register_values_10445f42 @ 0x10445f42
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a fixed sequence of constant values to a series of register-like targets via
 *   helper functions.
 * summary:
 *   The function takes a single parameter and passes it along with a hardcoded constant to
 *   30 different helper functions (write_masked_value_to_mmio_104461f8 through
 *   write_masked_value_to_mmio_10446486). The constants vary widely (0x0, 1, 0x24, 0x8100,
 *   etc.), suggesting configuration of multiple distinct settings or registers. No return
 *   value is used, and no other logic is present.
 * @end */

void lcd_timing_configure_mode_1(uint32_t param_1)

{
  lcd_timing_write_reg_02(param_1,0x8100);
  lcd_timing_write_reg_06(param_1,0x101);
  lcd_timing_write_reg_0a(param_1,0xdc10);
  lcd_timing_write_reg_0c(param_1,0xeb10);
  lcd_timing_write_reg_0e(param_1,0x7000);
  lcd_timing_write_reg_10(param_1,0xf010);
  lcd_timing_write_reg_12(param_1,0x7000);
  lcd_timing_write_reg_14(param_1,0xf010);
  lcd_timing_write_reg_16(param_1,0x24);
  lcd_timing_write_reg_18(param_1,0x392);
  lcd_timing_write_reg_1a(param_1,0);
  lcd_timing_write_reg_1b(param_1,0);
  lcd_timing_write_reg_28(param_1,0x106);
  lcd_timing_write_reg_2a(param_1,0x6b4);
  lcd_timing_write_reg_34(param_1,0x1c);
  lcd_timing_write_reg_36(param_1,0xf4);
  lcd_timing_write_reg_08(param_1,0);
  lcd_timing_write_reg_5e(param_1,0x1111);
  lcd_timing_write_reg_60(param_1,0xdc);
  lcd_timing_write_reg_20(param_1,0x100);
  lcd_timing_write_reg_22(param_1,1);
  lcd_timing_write_reg_24(param_1,0xc9);
  lcd_timing_write_reg_2c(param_1,4);
  lcd_timing_write_reg_2e(param_1,4);
  lcd_timing_write_reg_38(param_1,0x8000);
  lcd_timing_write_reg_3a(param_1,0xff00);
  lcd_timing_write_reg_3c(param_1,0x8000);
  lcd_timing_write_reg_3e(param_1,0xff00);
  lcd_timing_write_reg_40(param_1,0);
  lcd_timing_write_reg_42(param_1,0x8080);
  return;
}

/* @k10d write_fixed_register_values_10446024 @ 0x10446024
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a sequence of fixed constant values to a device via a series of register-write
 *   helper functions.
 * summary:
 *   The function takes a single parameter (likely a device handle or base address) and
 *   passes it along with a hardcoded constant to 30 different callee functions. The callees
 *   are unnamed, but their pattern suggests they are low-level register write or command
 *   send operations. The specific constants (e.g., 0x100, 0x8101, 0xdc10) are not
 *   identifiable as specific camera subsystem registers without further context, so the
 *   function appears to be a generic initialization or configuration routine for a
 *   peripheral.
 * @end */

void lcd_timing_configure_lcd_ntsc(uint32_t param_1)

{
  lcd_timing_write_reg_02(param_1,0x100);
  lcd_timing_write_reg_06(param_1,0x8101);
  lcd_timing_write_reg_0a(param_1,0xdc10);
  lcd_timing_write_reg_0c(param_1,0xeb10);
  lcd_timing_write_reg_0e(param_1,0x7000);
  lcd_timing_write_reg_10(param_1,0xf010);
  lcd_timing_write_reg_12(param_1,0x7000);
  lcd_timing_write_reg_14(param_1,0xf010);
  lcd_timing_write_reg_16(param_1,0x24);
  lcd_timing_write_reg_18(param_1,0x392);
  lcd_timing_write_reg_1a(param_1,0);
  lcd_timing_write_reg_1b(param_1,0);
  lcd_timing_write_reg_28(param_1,0x106);
  lcd_timing_write_reg_2a(param_1,0x6b4);
  lcd_timing_write_reg_34(param_1,0x1c);
  lcd_timing_write_reg_36(param_1,0xf4);
  lcd_timing_write_reg_08(param_1,0);
  lcd_timing_write_reg_5e(param_1,0x1111);
  lcd_timing_write_reg_60(param_1,0xdc);
  lcd_timing_write_reg_20(param_1,0x100);
  lcd_timing_write_reg_22(param_1,1);
  lcd_timing_write_reg_24(param_1,0xc9);
  lcd_timing_write_reg_2c(param_1,4);
  lcd_timing_write_reg_2e(param_1,4);
  lcd_timing_write_reg_38(param_1,0x8000);
  lcd_timing_write_reg_3a(param_1,0xff00);
  lcd_timing_write_reg_3c(param_1,0x8000);
  lcd_timing_write_reg_3e(param_1,0xff00);
  lcd_timing_write_reg_40(param_1,0);
  lcd_timing_write_reg_42(param_1,0x8080);
  return;
}

/* @k10d write_thirty_two_config_values @ 0x10446106
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a fixed sequence of 32 constant values to a target object via helper functions.
 * summary:
 *   The function takes a single pointer argument and passes it along with a specific
 *   constant to each of 32 distinct callee functions. The constants include various hex
 *   values like 0x500, 0x8101, and 0x1616. The callees are not named, so the specific
 *   subsystem or register being configured is unknown, but the pattern is a straightforward
 *   initialization or configuration sequence.
 * @end */

void lcd_timing_configure_pal(uint32_t param_1)

{
  lcd_timing_write_reg_02(param_1,0x500);
  lcd_timing_write_reg_06(param_1,0x8101);
  lcd_timing_write_reg_0a(param_1,0xdc10);
  lcd_timing_write_reg_0c(param_1,0xeb10);
  lcd_timing_write_reg_0e(param_1,0x7000);
  lcd_timing_write_reg_10(param_1,0xf010);
  lcd_timing_write_reg_12(param_1,0x7000);
  lcd_timing_write_reg_14(param_1,0xf010);
  lcd_timing_write_reg_16(param_1,0x24);
  lcd_timing_write_reg_18(param_1,0x392);
  lcd_timing_write_reg_1a(param_1,1);
  lcd_timing_write_reg_1b(param_1,0);
  lcd_timing_write_reg_28(param_1,0x138);
  lcd_timing_write_reg_2a(param_1,0x6c0);
  lcd_timing_write_reg_34(param_1,0);
  lcd_timing_write_reg_36(param_1,0);
  lcd_timing_write_reg_08(param_1,0);
  lcd_timing_write_reg_5e(param_1,0x1616);
  lcd_timing_write_reg_60(param_1,0xf0);
  lcd_timing_write_reg_20(param_1,0x100);
  lcd_timing_write_reg_22(param_1,1);
  lcd_timing_write_reg_24(param_1,0xc9);
  lcd_timing_write_reg_2c(param_1,4);
  lcd_timing_write_reg_2e(param_1,4);
  lcd_timing_write_reg_38(param_1,0x8000);
  lcd_timing_write_reg_3a(param_1,0xff00);
  lcd_timing_write_reg_3c(param_1,0x8000);
  lcd_timing_write_reg_3e(param_1,0xff00);
  lcd_timing_write_reg_40(param_1,0);
  lcd_timing_write_reg_42(param_1,0x8080);
  return;
}

/* @k10d write_masked_value_to_40040000 @ 0x104461e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_00(uint32_t param_1,ushort param_2)

{
  _DAT_40040000 = param_2 & 0x80c3;
  return;
}

/* @k10d write_masked_value_to_mmio_104461f8 @ 0x104461f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_02(uint32_t param_1,ushort param_2)

{
  _DAT_40040002 = param_2 & 0x8f73;
  return;
}

/* @k10d write_high_bits_to_40040004 @ 0x10446208
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_04(uint32_t param_1,ushort value)

{
  // mask out bits 14-15 (0xc000) of value and write them to HW reg 0x40040004
  *(volatile uint16_t *)&_DAT_40040004 = value & 0xc000; /* B-12s: sth store, not st */
  return;
}

/* @k10d write_masked_value_to_40040006 @ 0x10446218
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_06(uint32_t param_1,ushort param_2)

{
  _DAT_40040006 = param_2 & 0x8901;
  return;
}

/* @k10d write_masked_value_to_40040008 @ 0x10446228
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_08(uint32_t param_1,ushort param_2)

{
  _DAT_40040008 = param_2 & 0x4cff;
  return;
}

/* @k10d write_masked_value_to_4004000a @ 0x10446238
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_0a(uint32_t param_1,ushort param_2)

{
  _DAT_4004000a = param_2 & 0xff1f;
  return;
}

/* @k10d write_two_bytes_to_4004000c @ 0x10446248
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_0c(uint32_t param_1,uint16_t param_2)

{
  _DAT_4004000c = param_2;
  return;
}

/* @k10d write_masked_value_to_4004000e @ 0x10446252
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_0e(uint32_t param_1,ushort param_2)

{
  _DAT_4004000e = param_2 & 0xff1f;
  return;
}

/* @k10d write_two_bytes_to_40040010 @ 0x10446262
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_10(uint32_t param_1,uint16_t param_2)

{
  _DAT_40040010 = param_2;
  return;
}

/* @k10d write_masked_value_to_mmio_1044626c @ 0x1044626c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_12(uint32_t param_1,ushort param_2)

{
  _DAT_40040012 = param_2 & 0xff1f;
  return;
}

/* @k10d write_two_bytes_to_mmio_1044627c @ 0x1044627c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_14(uint32_t param_1,uint16_t param_2)

{
  _DAT_40040014 = param_2;
  return;
}

/* @k10d write_masked_value_to_mmio_10446286 @ 0x10446286
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_16(uint32_t param_1,ushort param_2)

{
  _DAT_40040016 = param_2 & 0x83ff;
  return;
}

/* @k10d write_masked_value_to_40040018 @ 0x10446296
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_18(uint32_t param_1,ushort param_2)

{
  _DAT_40040018 = param_2 & 0x3ff;
  return;
}

/* @k10d write_byte_to_0x4004001a @ 0x104462a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void lcd_timing_write_reg_1a(uint32_t param_1,uint8_t param_2)

{
  DAT_4004001a = param_2;
  return;
}

/* @k10d write_byte_to_4004001b @ 0x104462b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void lcd_timing_write_reg_1b(uint32_t param_1,uint8_t param_2)

{
  DAT_4004001b = param_2;
  return;
}

/* @k10d write_masked_value_to_40040020 @ 0x104462ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_20(uint32_t param_1,ushort param_2)

{
  _DAT_40040020 = param_2 & 0xc91f;
  return;
}

/* @k10d write_masked_value_to_40040022 @ 0x104462ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_22(uint32_t param_1,ushort param_2)

{
  _DAT_40040022 = param_2 & 0x8007;
  return;
}

/* @k10d write_masked_value_to_40040024 @ 0x104462da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_24(uint32_t param_1,ushort param_2)

{
  _DAT_40040024 = param_2 & 0x8bff;
  return;
}

/* @k10d write_masked_value_to_40040028 @ 0x104462fa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_28(uint32_t param_1,ushort param_2)

{
  _DAT_40040028 = param_2 & 0x83ff;
  return;
}

/* @k10d write_mmio_word_to_4004002a @ 0x1044630a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_2a(uint32_t param_1,ushort param_2)

{
  _DAT_4004002a = param_2 & 0xfff;
  return;
}

/* @k10d write_masked_value_to_4004002c @ 0x1044631a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_2c(uint32_t param_1,ushort param_2)

{
  _DAT_4004002c = param_2 & 0x801f;
  return;
}

/* @k10d write_low_byte_to_4004002e @ 0x1044632a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_2e(uint32_t param_1,ushort param_2)

{
  _DAT_4004002e = param_2 & 0xff;
  return;
}

/* @k10d write_low_five_bits_to_mmio @ 0x1044634e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_34(uint32_t param_1,ushort param_2)

{
  _DAT_40040034 = param_2 & 0x1f;
  return;
}

/* @k10d write_masked_value_to_40040036 @ 0x1044635c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_36(uint32_t param_1,ushort param_2)

{
  _DAT_40040036 = param_2 & 0xfc;
  return;
}

/* @k10d write_masked_value_to_40040038 @ 0x1044636a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_38(uint32_t param_1,ushort param_2)

{
  _DAT_40040038 = param_2 & 0xff1f;
  return;
}

/* @k10d write_two_bytes_to_mmio_1044637a @ 0x1044637a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_3a(uint32_t param_1,uint16_t param_2)

{
  _DAT_4004003a = param_2;
  return;
}

/* @k10d write_masked_value_to_4004003c @ 0x10446384
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_3c(uint32_t param_1,ushort param_2)

{
  _DAT_4004003c = param_2 & 0xff1f;
  return;
}

/* @k10d store_param2_to_dat_4004003e @ 0x10446394
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes the second argument to the global variable at 0x4004003e.
 * summary:
 *   The function takes two parameters but only uses the second one (param_2), storing it
 *   into the global DAT_4004003e. The first parameter (param_1) is ignored. No other side
 *   effects or callees are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_3e(uint32_t param_1,uint16_t param_2)

{
  _DAT_4004003e = param_2;
  return;
}

/* @k10d write_low_byte_to_0x40040040 @ 0x1044639e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_40(uint32_t param_1,ushort param_2)

{
  _DAT_40040040 = param_2 & 0xff;
  return;
}

/* @k10d write_two_bytes_to_mmio_104463aa @ 0x104463aa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_42(uint32_t param_1,uint16_t param_2)

{
  _DAT_40040042 = param_2;
  return;
}

/* @k10d write_masked_value_to_mmio_10446476 @ 0x10446476
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_5e(uint32_t param_1,ushort param_2)

{
  _DAT_4004005e = param_2 & 0x1f1f;
  return;
}

/* @k10d write_masked_value_to_mmio_10446486 @ 0x10446486
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lcd_timing_write_reg_60(uint32_t param_1,ushort param_2)

{
  _DAT_40040060 = param_2 & 0x1ff;
  return;
}

/* @k10d read_status_word_40040000 @ 0x10446496
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort lcd_timing_read_reg_00(void)

{
  return _DAT_40040000 & 0x80c3;
}

/* @k10d read_display_controller_status_bits @ 0x104464ba
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads and masks bits 14-15 of the display controller status register at 0x40040004.
 * summary:
 *   The function performs a single MMIO read from 0x40040004 and returns the result masked
 *   with 0xc000. The caller osd_display_driver_enable uses this value to check the controller
 *   state before enabling the rear display. The specific meaning of bits 14-15 in the
 *   display controller status word is not defined in the provided brief.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort lcd_timing_read_output_status(uint32_t param_x0)

{
  return _DAT_40040004 & 0xc000;
}
