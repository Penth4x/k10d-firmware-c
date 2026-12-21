/* Target #97 Phase A: LcdTimingDriver (cls_105a1748) verbatim consolidation (46 -> 1).
 * 0x10445d6c..0x104464ba (0x40040000 LCD timing/sync MMIO) from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"

/* @k10d cls_105a1748_new @ 0x10445d6c
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a1748; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a1748 (vtable 0x105a1748, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105a1748; returns param_1
 * @end */

cls_1059e2e0 * cls_105a1748_new(cls_105a1748 *param_1)

{
  if ((param_1 != (cls_105a1748 *)0x0) ||
     (param_1 = (cls_105a1748 *)heap_alloc((void *)0x10), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a1748/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a1770/*ROM*/;
  }
  return (cls_1059e2e0 *)param_1;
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

void cls_105a1748_delete(cls_105a1748 *param_1,uint param_2)

{
  if (param_1 != (cls_105a1748 *)0x0) {
    param_1->field_0x4 = 0x105a1748/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a1770/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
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

uint32_t return_true_stub_10445dee(void)

{
  return 1;
}

/* @k10d return_constant_one_10445df2 @ 0x10445df2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_10445df2(void)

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
uint32_t empty_stub_10445df6(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d clear_four_status_flags @ 0x10445df8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void clear_four_status_flags(uint32_t param_1)

{
  ushort uVar1;
  
  uVar1 = read_status_word_40040000();
  write_masked_value_to_40040000(param_1,uVar1 | 0x8000);
  uVar1 = read_status_word_40040000();
  write_masked_value_to_40040000(param_1,uVar1 & 0xff7f);
  uVar1 = read_status_word_40040000();
  write_masked_value_to_40040000(param_1,uVar1 & 0xff3f);
  uVar1 = read_status_word_40040000();
  write_masked_value_to_40040000(param_1,uVar1 & 0xfffc);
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

void call_subroutine_with_zero(uint32_t value)

{
  // Forward the caller's value as the 1st arg (r4, untouched) and 0 as the 2nd arg
  // (r5, loaded in the call's delay slot); the callee's return value is discarded.
  write_high_bits_to_40040004(value, 0);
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

void call_helper_with_0x4000_10445e54(uint32_t param_1)

{
  write_high_bits_to_40040004(param_1,0x4000);
  return;
}

/* @k10d write_fixed_values_to_register_block @ 0x10445e60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_fixed_values_to_register_block(uint32_t param_1)

{
  write_masked_value_to_mmio_104461f8(param_1,0x8100);
  write_masked_value_to_40040006(param_1,0x101);
  write_masked_value_to_4004000a(param_1,0xdc10);
  write_two_bytes_to_4004000c(param_1,0xeb10);
  write_masked_value_to_4004000e(param_1,0x7000);
  write_two_bytes_to_40040010(param_1,0xf010);
  write_masked_value_to_mmio_1044626c(param_1,0x7000);
  write_two_bytes_to_mmio_1044627c(param_1,0xf010);
  write_masked_value_to_mmio_10446286(param_1,0x24);
  write_masked_value_to_40040018(param_1,0x392);
  write_byte_to_0x4004001a(param_1,0);
  write_byte_to_4004001b(param_1,0);
  write_masked_value_to_40040028(param_1,0x106);
  write_mmio_word_to_4004002a(param_1,0x6b4);
  write_low_five_bits_to_mmio(param_1,0x1c);
  write_masked_value_to_40040036(param_1,0xf4);
  write_masked_value_to_40040008(param_1,0);
  write_masked_value_to_mmio_10446476(param_1,0x1111);
  write_masked_value_to_mmio_10446486(param_1,0xdc);
  write_masked_value_to_40040020(param_1,0x100);
  write_masked_value_to_40040022(param_1,1);
  write_masked_value_to_40040024(param_1,0xc9);
  write_masked_value_to_4004002c(param_1,4);
  write_low_byte_to_4004002e(param_1,4);
  write_masked_value_to_40040038(param_1,0x8000);
  write_two_bytes_to_mmio_1044637a(param_1,0xff00);
  write_masked_value_to_4004003c(param_1,0x8000);
  store_param2_to_dat_4004003e(param_1,0xff00);
  write_low_byte_to_0x40040040(param_1,0);
  write_two_bytes_to_mmio_104463aa(param_1,0x8080);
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

void write_fixed_register_values_10445f42(uint32_t param_1)

{
  write_masked_value_to_mmio_104461f8(param_1,0x8100);
  write_masked_value_to_40040006(param_1,0x101);
  write_masked_value_to_4004000a(param_1,0xdc10);
  write_two_bytes_to_4004000c(param_1,0xeb10);
  write_masked_value_to_4004000e(param_1,0x7000);
  write_two_bytes_to_40040010(param_1,0xf010);
  write_masked_value_to_mmio_1044626c(param_1,0x7000);
  write_two_bytes_to_mmio_1044627c(param_1,0xf010);
  write_masked_value_to_mmio_10446286(param_1,0x24);
  write_masked_value_to_40040018(param_1,0x392);
  write_byte_to_0x4004001a(param_1,0);
  write_byte_to_4004001b(param_1,0);
  write_masked_value_to_40040028(param_1,0x106);
  write_mmio_word_to_4004002a(param_1,0x6b4);
  write_low_five_bits_to_mmio(param_1,0x1c);
  write_masked_value_to_40040036(param_1,0xf4);
  write_masked_value_to_40040008(param_1,0);
  write_masked_value_to_mmio_10446476(param_1,0x1111);
  write_masked_value_to_mmio_10446486(param_1,0xdc);
  write_masked_value_to_40040020(param_1,0x100);
  write_masked_value_to_40040022(param_1,1);
  write_masked_value_to_40040024(param_1,0xc9);
  write_masked_value_to_4004002c(param_1,4);
  write_low_byte_to_4004002e(param_1,4);
  write_masked_value_to_40040038(param_1,0x8000);
  write_two_bytes_to_mmio_1044637a(param_1,0xff00);
  write_masked_value_to_4004003c(param_1,0x8000);
  store_param2_to_dat_4004003e(param_1,0xff00);
  write_low_byte_to_0x40040040(param_1,0);
  write_two_bytes_to_mmio_104463aa(param_1,0x8080);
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

void write_fixed_register_values_10446024(uint32_t param_1)

{
  write_masked_value_to_mmio_104461f8(param_1,0x100);
  write_masked_value_to_40040006(param_1,0x8101);
  write_masked_value_to_4004000a(param_1,0xdc10);
  write_two_bytes_to_4004000c(param_1,0xeb10);
  write_masked_value_to_4004000e(param_1,0x7000);
  write_two_bytes_to_40040010(param_1,0xf010);
  write_masked_value_to_mmio_1044626c(param_1,0x7000);
  write_two_bytes_to_mmio_1044627c(param_1,0xf010);
  write_masked_value_to_mmio_10446286(param_1,0x24);
  write_masked_value_to_40040018(param_1,0x392);
  write_byte_to_0x4004001a(param_1,0);
  write_byte_to_4004001b(param_1,0);
  write_masked_value_to_40040028(param_1,0x106);
  write_mmio_word_to_4004002a(param_1,0x6b4);
  write_low_five_bits_to_mmio(param_1,0x1c);
  write_masked_value_to_40040036(param_1,0xf4);
  write_masked_value_to_40040008(param_1,0);
  write_masked_value_to_mmio_10446476(param_1,0x1111);
  write_masked_value_to_mmio_10446486(param_1,0xdc);
  write_masked_value_to_40040020(param_1,0x100);
  write_masked_value_to_40040022(param_1,1);
  write_masked_value_to_40040024(param_1,0xc9);
  write_masked_value_to_4004002c(param_1,4);
  write_low_byte_to_4004002e(param_1,4);
  write_masked_value_to_40040038(param_1,0x8000);
  write_two_bytes_to_mmio_1044637a(param_1,0xff00);
  write_masked_value_to_4004003c(param_1,0x8000);
  store_param2_to_dat_4004003e(param_1,0xff00);
  write_low_byte_to_0x40040040(param_1,0);
  write_two_bytes_to_mmio_104463aa(param_1,0x8080);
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

void write_thirty_two_config_values(uint32_t param_1)

{
  write_masked_value_to_mmio_104461f8(param_1,0x500);
  write_masked_value_to_40040006(param_1,0x8101);
  write_masked_value_to_4004000a(param_1,0xdc10);
  write_two_bytes_to_4004000c(param_1,0xeb10);
  write_masked_value_to_4004000e(param_1,0x7000);
  write_two_bytes_to_40040010(param_1,0xf010);
  write_masked_value_to_mmio_1044626c(param_1,0x7000);
  write_two_bytes_to_mmio_1044627c(param_1,0xf010);
  write_masked_value_to_mmio_10446286(param_1,0x24);
  write_masked_value_to_40040018(param_1,0x392);
  write_byte_to_0x4004001a(param_1,1);
  write_byte_to_4004001b(param_1,0);
  write_masked_value_to_40040028(param_1,0x138);
  write_mmio_word_to_4004002a(param_1,0x6c0);
  write_low_five_bits_to_mmio(param_1,0);
  write_masked_value_to_40040036(param_1,0);
  write_masked_value_to_40040008(param_1,0);
  write_masked_value_to_mmio_10446476(param_1,0x1616);
  write_masked_value_to_mmio_10446486(param_1,0xf0);
  write_masked_value_to_40040020(param_1,0x100);
  write_masked_value_to_40040022(param_1,1);
  write_masked_value_to_40040024(param_1,0xc9);
  write_masked_value_to_4004002c(param_1,4);
  write_low_byte_to_4004002e(param_1,4);
  write_masked_value_to_40040038(param_1,0x8000);
  write_two_bytes_to_mmio_1044637a(param_1,0xff00);
  write_masked_value_to_4004003c(param_1,0x8000);
  store_param2_to_dat_4004003e(param_1,0xff00);
  write_low_byte_to_0x40040040(param_1,0);
  write_two_bytes_to_mmio_104463aa(param_1,0x8080);
  return;
}

/* @k10d write_masked_value_to_40040000 @ 0x104461e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_40040000(uint32_t param_1,ushort param_2)

{
  _DAT_40040000 = param_2 & 0x80c3;
  return;
}

/* @k10d write_masked_value_to_mmio_104461f8 @ 0x104461f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_mmio_104461f8(uint32_t param_1,ushort param_2)

{
  _DAT_40040002 = param_2 & 0x8f73;
  return;
}

/* @k10d write_high_bits_to_40040004 @ 0x10446208
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_high_bits_to_40040004(uint32_t param_1,ushort value)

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

void write_masked_value_to_40040006(uint32_t param_1,ushort param_2)

{
  _DAT_40040006 = param_2 & 0x8901;
  return;
}

/* @k10d write_masked_value_to_40040008 @ 0x10446228
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_40040008(uint32_t param_1,ushort param_2)

{
  _DAT_40040008 = param_2 & 0x4cff;
  return;
}

/* @k10d write_masked_value_to_4004000a @ 0x10446238
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_4004000a(uint32_t param_1,ushort param_2)

{
  _DAT_4004000a = param_2 & 0xff1f;
  return;
}

/* @k10d write_two_bytes_to_4004000c @ 0x10446248
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_4004000c(uint32_t param_1,uint16_t param_2)

{
  _DAT_4004000c = param_2;
  return;
}

/* @k10d write_masked_value_to_4004000e @ 0x10446252
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_4004000e(uint32_t param_1,ushort param_2)

{
  _DAT_4004000e = param_2 & 0xff1f;
  return;
}

/* @k10d write_two_bytes_to_40040010 @ 0x10446262
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_40040010(uint32_t param_1,uint16_t param_2)

{
  _DAT_40040010 = param_2;
  return;
}

/* @k10d write_masked_value_to_mmio_1044626c @ 0x1044626c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_mmio_1044626c(uint32_t param_1,ushort param_2)

{
  _DAT_40040012 = param_2 & 0xff1f;
  return;
}

/* @k10d write_two_bytes_to_mmio_1044627c @ 0x1044627c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_mmio_1044627c(uint32_t param_1,uint16_t param_2)

{
  _DAT_40040014 = param_2;
  return;
}

/* @k10d write_masked_value_to_mmio_10446286 @ 0x10446286
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_mmio_10446286(uint32_t param_1,ushort param_2)

{
  _DAT_40040016 = param_2 & 0x83ff;
  return;
}

/* @k10d write_masked_value_to_40040018 @ 0x10446296
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_40040018(uint32_t param_1,ushort param_2)

{
  _DAT_40040018 = param_2 & 0x3ff;
  return;
}

/* @k10d write_byte_to_0x4004001a @ 0x104462a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_byte_to_0x4004001a(uint32_t param_1,uint8_t param_2)

{
  DAT_4004001a = param_2;
  return;
}

/* @k10d write_byte_to_4004001b @ 0x104462b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_byte_to_4004001b(uint32_t param_1,uint8_t param_2)

{
  DAT_4004001b = param_2;
  return;
}

/* @k10d write_masked_value_to_40040020 @ 0x104462ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_40040020(uint32_t param_1,ushort param_2)

{
  _DAT_40040020 = param_2 & 0xc91f;
  return;
}

/* @k10d write_masked_value_to_40040022 @ 0x104462ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_40040022(uint32_t param_1,ushort param_2)

{
  _DAT_40040022 = param_2 & 0x8007;
  return;
}

/* @k10d write_masked_value_to_40040024 @ 0x104462da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_40040024(uint32_t param_1,ushort param_2)

{
  _DAT_40040024 = param_2 & 0x8bff;
  return;
}

/* @k10d write_masked_value_to_40040028 @ 0x104462fa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_40040028(uint32_t param_1,ushort param_2)

{
  _DAT_40040028 = param_2 & 0x83ff;
  return;
}

/* @k10d write_mmio_word_to_4004002a @ 0x1044630a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_mmio_word_to_4004002a(uint32_t param_1,ushort param_2)

{
  _DAT_4004002a = param_2 & 0xfff;
  return;
}

/* @k10d write_masked_value_to_4004002c @ 0x1044631a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_4004002c(uint32_t param_1,ushort param_2)

{
  _DAT_4004002c = param_2 & 0x801f;
  return;
}

/* @k10d write_low_byte_to_4004002e @ 0x1044632a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_low_byte_to_4004002e(uint32_t param_1,ushort param_2)

{
  _DAT_4004002e = param_2 & 0xff;
  return;
}

/* @k10d write_low_five_bits_to_mmio @ 0x1044634e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_low_five_bits_to_mmio(uint32_t param_1,ushort param_2)

{
  _DAT_40040034 = param_2 & 0x1f;
  return;
}

/* @k10d write_masked_value_to_40040036 @ 0x1044635c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_40040036(uint32_t param_1,ushort param_2)

{
  _DAT_40040036 = param_2 & 0xfc;
  return;
}

/* @k10d write_masked_value_to_40040038 @ 0x1044636a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_40040038(uint32_t param_1,ushort param_2)

{
  _DAT_40040038 = param_2 & 0xff1f;
  return;
}

/* @k10d write_two_bytes_to_mmio_1044637a @ 0x1044637a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_mmio_1044637a(uint32_t param_1,uint16_t param_2)

{
  _DAT_4004003a = param_2;
  return;
}

/* @k10d write_masked_value_to_4004003c @ 0x10446384
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_4004003c(uint32_t param_1,ushort param_2)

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

void store_param2_to_dat_4004003e(uint32_t param_1,uint16_t param_2)

{
  _DAT_4004003e = param_2;
  return;
}

/* @k10d write_low_byte_to_0x40040040 @ 0x1044639e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_low_byte_to_0x40040040(uint32_t param_1,ushort param_2)

{
  _DAT_40040040 = param_2 & 0xff;
  return;
}

/* @k10d write_two_bytes_to_mmio_104463aa @ 0x104463aa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_mmio_104463aa(uint32_t param_1,uint16_t param_2)

{
  _DAT_40040042 = param_2;
  return;
}

/* @k10d write_masked_value_to_mmio_10446476 @ 0x10446476
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_mmio_10446476(uint32_t param_1,ushort param_2)

{
  _DAT_4004005e = param_2 & 0x1f1f;
  return;
}

/* @k10d write_masked_value_to_mmio_10446486 @ 0x10446486
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_mmio_10446486(uint32_t param_1,ushort param_2)

{
  _DAT_40040060 = param_2 & 0x1ff;
  return;
}

/* @k10d read_status_word_40040000 @ 0x10446496
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort read_status_word_40040000(void)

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

ushort read_display_controller_status_bits(uint32_t param_x0)

{
  return _DAT_40040004 & 0xc000;
}
