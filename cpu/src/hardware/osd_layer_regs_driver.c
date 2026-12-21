/* Target #98 Phase A: OsdLayerRegsDriver (cls_105a16c8) verbatim consolidation (67 -> 1).
 * 0x10445116..0x10445d60 (0x400403xx OSD/Video Layer B MMIO) from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"

/* @k10d cls_105a16c8_new @ 0x10445116
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a16c8; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a16c8 (vtable 0x105a16c8, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105a16c8; returns param_1
 * @end */

cls_1059e2e0 * cls_105a16c8_new(cls_105a16c8 *param_1)

{
  if ((param_1 != (cls_105a16c8 *)0x0) ||
     (param_1 = (cls_105a16c8 *)heap_alloc((void *)0x10), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a16c8/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a16f0/*ROM*/;
  }
  return (cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a16c8_delete @ 0x10445156
 * name: verified (structural evidence: stores vtable 0x105a16c8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a16c8 (vtable 0x105a16c8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a16c8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a16c8_delete(cls_105a16c8 *param_1,uint param_2)

{
  if (param_1 != (cls_105a16c8 *)0x0) {
    param_1->field_0x4 = 0x105a16c8/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a16f0/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_true_stub_10445198 @ 0x10445198
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a virtual method (slot 2) of class cls_105a16c8 that simply returns 1.
 *   It has no callees and performs no side effects. The specific camera subsystem role
 *   cannot be determined from the code alone.
 * @end */

uint32_t return_true_stub_10445198(void)

{
  return 1;
}

/* @k10d return_true_stub_1044519c @ 0x1044519c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a virtual method (slot 3) of class cls_105a16c8 that simply returns 1.
 *   It has no arguments, no side effects, and no callees. The specific camera subsystem
 *   role cannot be determined from the code alone.
 * @end */

uint32_t return_true_stub_1044519c(void)

{
  return 1;
}

/* @k10d empty_stub_104451a0 @ 0x104451a0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_true_stub_1044519c 0x1044519c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104451a0(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d reset_object_fields_to_defaults @ 0x104451a2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sets a series of fields on the object pointed to by param_1 to specific default values.
 * summary:
 *   The function calls a sequence of 24 helper functions, each taking the object pointer
 *   and a specific constant value. The constants include 0xf0f, 0x40, 0x1e, 0xffc0, and 0.
 *   This pattern is consistent with initializing or resetting multiple fields of a struct
 *   to their default or initial states. The caller is a virtual method, suggesting this is
 *   part of an object's lifecycle or state management.
 * @end */

void reset_object_fields_to_defaults(uint32_t param_1)

{
  write_low_sixteen_bits_to_ram_10445760(param_1,0xf0f);
  write_low_sixteen_bits_to_ram_10445770(param_1,0xf0f);
  write_masked_value_to_ram(param_1,0xf0f);
  write_bits_10_11_to_4004038c(param_1,0x40);
  write_masked_byte_to_mmio(param_1,0x1e);
  write_two_bytes_to_mmio_104455e4(param_1,0xffc0);
  write_two_bytes_to_mmio_104455ee(param_1,0xffc0);
  write_two_bytes_to_mmio_104455f8(param_1,0xffc0);
  write_two_bytes_to_mmio_10445602(param_1,0xffc0);
  write_two_bytes_to_mmio_1044560c(param_1,0xffc0);
  write_two_bytes_to_mmio_10445616(param_1,0xffc0);
  write_two_bytes_to_mmio_10445620(param_1,0xffc0);
  write_two_bytes_to_mmio_1044562a(param_1,0xffc0);
  write_two_bytes_to_mmio_10445634(param_1,0xffc0);
  write_two_bytes_to_mmio_1044563e(param_1,0xffc0);
  write_two_bytes_to_mmio_10445648(param_1,0xffc0);
  write_two_bytes_to_mmio_10445652(param_1,0xffc0);
  write_two_bytes_to_mmio_1044565c(param_1,0xffc0);
  write_two_bytes_to_mmio_10445666(param_1,0xffc0);
  write_two_bytes_to_mmio_10445670(param_1,0xffc0);
  write_two_bytes_to_mmio_1044567a(param_1,0xffc0);
  write_masked_value_to_40040300(param_1,0);
  write_masked_value_to_40040320(param_1,0);
  write_masked_value_to_mmio_10445592(param_1,0);
  return;
}

/* @k10d reset_display_layer_registers_10445262 @ 0x10445262
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a fixed set of configuration values to display controller registers via a series
 *   of helper calls.
 * summary:
 *   The function takes a single parameter (likely a base address or object pointer) and
 *   passes it along with specific constants to eleven different helper functions. The
 *   constants include 0x280, 0x1e0, 0, and 0x4004, which appear to be register offsets or
 *   configuration values. Given the caller 'osd_display_driver_enable' and the brief's mention
 *   of display-controller I/O at 0x5c000000, this function likely configures the display
 *   layers or channels before enabling output. The specific roles of the individual helper
 *   functions are unknown, but they collectively set up the display state.
 * @end */

void reset_display_layer_registers_10445262(uint32_t param_1)

{
  write_low_nibble_to_mmio(param_1,0x280);
  write_masked_value_to_mmio_10445452(param_1,0x1e0);
  write_masked_value_to_40040304(param_1,0);
  write_masked_value_to_mmio_104454a8(param_1,0);
  write_masked_value_to_40040300(param_1,0x4004);
  write_low_byte_to_4004033c(param_1,0x280);
  write_masked_value_to_4004033e(param_1,0x1e0);
  write_masked_value_to_mmio_104454fa(param_1,0);
  write_masked_value_to_dat_40040324(param_1,0);
  write_masked_value_to_40040326(param_1,0);
  write_masked_value_to_40040320(param_1,0x4004);
  return;
}

/* @k10d reset_display_layer_registers_104452ba @ 0x104452ba
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a fixed set of configuration values to display controller registers via a series
 *   of helper calls.
 * summary:
 *   The function takes a single parameter (likely a base address or object pointer) and
 *   passes it along with specific constants to eleven different helper functions. The
 *   constants include 0x280, 0x1e0, 0x4000, and 0, suggesting it is configuring specific
 *   display layers, offsets, or control flags. It is called by osd_display_driver_enable,
 *   indicating it is part of the display initialization or state reset sequence.
 * @end */

void reset_display_layer_registers_104452ba(uint32_t param_1)

{
  write_low_nibble_to_mmio(param_1,0x280);
  write_masked_value_to_mmio_10445452(param_1,0x1e0);
  write_masked_value_to_40040304(param_1,0);
  write_masked_value_to_mmio_104454a8(param_1,0);
  write_masked_value_to_40040300(param_1,0x4000);
  write_low_byte_to_4004033c(param_1,0x280);
  write_masked_value_to_4004033e(param_1,0x1e0);
  write_masked_value_to_mmio_104454fa(param_1,0);
  write_masked_value_to_dat_40040324(param_1,0);
  write_masked_value_to_40040326(param_1,0);
  write_masked_value_to_40040320(param_1,0x4000);
  return;
}

/* @k10d call_two_initializers_with_zero @ 0x10445312
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions with the given parameter and a zero second argument.
 * summary:
 *   The function takes a single parameter and passes it to write_masked_value_to_40040300
 *   and write_masked_value_to_40040320, each with a second argument of 0. No other
 *   operations or side effects are visible in the pseudocode. The specific roles of the
 *   callees are unknown, so the behavior is described mechanically.
 * @end */

void call_two_initializers_with_zero(uint32_t param_1)

{
  write_masked_value_to_40040300(param_1,0);
  write_masked_value_to_40040320(param_1,0);
  return;
}

/* @k10d write_three_config_values @ 0x10445328
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_three_config_values(uint32_t param_1,uint param_2)

{
  write_masked_value_to_40040308(param_1,param_2);
  write_masked_value_to_mmio_10445474(param_1,0x4b000);
  write_masked_value_to_dat_40040310(param_1,0x5dc00);
  return;
}

/* @k10d display_set_layer_b_frame @ 0x10445346
 * name: verified (structural evidence: decomp + emulator: boot writes 0x0fb10c00 / 0x0fb81400; the rendered layer B and its alpha plane match)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Points display-controller layer B (bank 0x40040320) at a frame: base +0x328 = param_2,
 *   Cb offset +0x32c = 0x4b000, Cr offset +0x330 = 0x5dc00, alpha plane +0x334 = param_2 +
 *   0x70800 (640x480 YCbCr 4:2:0 plus 4-bit alpha).
 * summary:
 *   VERIFIED: decomp + emulator: boot writes 0x0fb10c00 / 0x0fb81400; the rendered layer B
 *   and its alpha plane match
 * @end */

void display_set_layer_b_frame(uint32_t param_1,int param_2)

{
  display_write_layer_b_base(param_1,param_2);
  write_display_layer_b_cb_offset(param_1,0x4b000);
  write_display_layer_c_base(param_1,0x5dc00);
  write_display_layer_b_alpha_base(param_1,param_2 + 0x70800);
  return;
}

/* @k10d set_three_parameters @ 0x10445370
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sets three separate parameters on an object by calling three distinct setter functions.
 * summary:
 *   The function takes an object pointer and three values, then calls three separate
 *   functions (write_masked_value_to_40040308, write_masked_value_to_mmio_10445474,
 *   write_masked_value_to_dat_40040310), passing the object and one value to each. The
 *   specific roles of the callees are unknown, so the exact nature of the parameters cannot
 *   be determined. This appears to be a convenience wrapper for setting multiple properties
 *   at once.
 * @end */

void set_three_parameters(uint32_t param_1,uint param_2,uint32_t param_3,uint32_t param_4)

{
  write_masked_value_to_40040308(param_1,param_2);
  write_masked_value_to_mmio_10445474(param_1,param_3);
  write_masked_value_to_dat_40040310(param_1,param_4);
  return;
}

/* @k10d write_display_layer_b_registers @ 0x1044538e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_display_layer_b_registers(uint32_t param_1,uint param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5)

{
  display_write_layer_b_base(param_1,param_2);
  write_display_layer_b_cb_offset(param_1,param_3);
  write_display_layer_c_base(param_1,param_4);
  write_display_layer_b_alpha_base(param_1,param_5);
  return;
}

/* @k10d call_two_param_helpers @ 0x104453b6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions with the same first argument and fixed second constants.
 * summary:
 *   The function takes a single pointer-like argument and passes it to
 *   write_masked_value_to_dat_40040338 with 0x7fff and to
 *   write_masked_value_to_mmio_10445582 with 0x20. No local state is modified and no return
 *   value is produced. The roles of the callees are unknown, so the subsystem cannot be
 *   determined.
 * @end */

void call_two_param_helpers(uint32_t param_1)

{
  write_masked_value_to_dat_40040338(param_1,0x7fff);
  write_masked_value_to_mmio_10445582(param_1,0x20);
  return;
}

/* @k10d call_subroutine_with_0x8000 @ 0x104453ce
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls write_high_bits_to_mmio with the input parameter and the constant 0x8000.
 * summary:
 *   This function is a thin wrapper that forwards its single argument to
 *   write_high_bits_to_mmio, appending the constant 0x8000 as a second parameter. No other
 *   operations or side effects are visible in the pseudocode. The specific role of
 *   write_high_bits_to_mmio is unknown, so the camera subsystem context cannot be
 *   determined.
 * @end */

void call_subroutine_with_0x8000(uint32_t param_1)

{
  write_high_bits_to_mmio(param_1,0x8000);
  return;
}

/* @k10d call_helper_with_0x4000_104453da @ 0x104453da
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the input argument and the constant 0x4000 to a single callee.
 * summary:
 *   This function is a thin wrapper that forwards its single parameter and the constant
 *   0x4000 to write_high_bits_to_mmio. It performs no other operations, local variable
 *   manipulation, or state changes. The specific role of the callee is unknown, so the
 *   wrapper's behavior is described mechanically.
 * @end */

void call_helper_with_0x4000_104453da(uint32_t param_1)

{
  write_high_bits_to_mmio(param_1,0x4000);
  return;
}

/* @k10d call_helper_with_0xc000_104453e6 @ 0x104453e6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls write_high_bits_to_mmio with the input parameter and the constant 0xc000.
 * summary:
 *   This function is a thin wrapper that forwards its single argument to
 *   write_high_bits_to_mmio along with the constant 0xc000. It performs no other operations
 *   or side effects. The specific role of write_high_bits_to_mmio is unknown, so the camera
 *   subsystem context cannot be determined.
 * @end */

void call_helper_with_0xc000_104453e6(uint32_t param_1)

{
  write_high_bits_to_mmio(param_1,0xc000);
  return;
}

/* @k10d write_masked_value_to_40040300 @ 0x10445432
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_40040300(uint32_t base,ushort value)

{
  /* mask 0xcd87 keeps the writable bits of the 0x40040300 layer register */
  _DAT_40040300 = value & 0xcd87;
  return;
}

/* @k10d write_low_nibble_to_mmio @ 0x10445442
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes the lower 4 bits of param_2 to the MMIO address 0x40040318.
 * summary:
 *   The function masks the input parameter param_2 with 0xff0 and stores the result in the
 *   global variable _DAT_40040318. The address 0x40040318 is not listed in the Tier 1
 *   memory regions of the project brief, so its specific hardware role is unknown. No
 *   callees are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_low_nibble_to_mmio(uint32_t param_1,ushort param_2)

{
  _DAT_40040318 = param_2 & 0xff0;
  return;
}

/* @k10d write_masked_value_to_mmio_10445452 @ 0x10445452
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_mmio_10445452(uint32_t param_1,ushort param_2)

{
  _DAT_4004031a = param_2 & 0xffe;
  return;
}

/* @k10d write_masked_value_to_40040308 @ 0x10445462
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_40040308(uint32_t param_1,uint param_2)

{
  _DAT_40040308 = param_2 & 0x3ffffff0;
  return;
}

/* @k10d write_masked_value_to_mmio_10445474 @ 0x10445474
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_mmio_10445474(uint32_t param_1,uint param_2)

{
  _DAT_4004030c = param_2 & 0x3ffffff8;
  return;
}

/* @k10d write_masked_value_to_dat_40040310 @ 0x10445486
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_dat_40040310(uint32_t param_1,uint param_2)

{
  _DAT_40040310 = param_2 & 0x3ffffff8;
  return;
}

/* @k10d write_masked_value_to_40040304 @ 0x10445498
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_40040304(uint32_t param_1,ushort param_2)

{
  _DAT_40040304 = param_2 & 0x7ff0;
  return;
}

/* @k10d write_masked_value_to_mmio_104454a8 @ 0x104454a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_mmio_104454a8(uint32_t param_1,ushort param_2)

{
  _DAT_40040306 = param_2 & 0x7ff0;
  return;
}

/* @k10d FUN_104454b8 @ 0x104454b8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_masked_value_to_mmio_104454a8 0x104454a8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104454b8(uint32_t param_1,uint param_2)

{
  DAT_40040314 = param_2 & 0xc0ffffff;
  return;
}

/* @k10d write_masked_value_to_40040320 @ 0x104454ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_40040320(uint32_t layer,ushort value)

{
  // 0xc107 keeps only the writable bits of the 0x40040320 register
  _DAT_40040320 = value & 0xc107;
  return;
}

/* @k10d write_low_byte_to_4004033c @ 0x104454da
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes the lower 11 bits of param_2 to the global DAT_4004033c.
 * summary:
 *   The function masks param_2 with 0xff8 and stores the result in DAT_4004033c. It has no
 *   callees and no other side effects. The role of DAT_4004033c is not determinable from
 *   the provided pseudocode or brief.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_low_byte_to_4004033c(uint32_t param_1,ushort param_2)

{
  _DAT_4004033c = param_2 & 0xff8;
  return;
}

/* @k10d write_masked_value_to_4004033e @ 0x104454ea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_4004033e(uint32_t param_1,ushort param_2)

{
  _DAT_4004033e = param_2 & 0xffe;
  return;
}

/* @k10d write_masked_value_to_mmio_104454fa @ 0x104454fa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_mmio_104454fa(uint32_t param_1,ushort param_2)

{
  _DAT_40040322 = param_2 & 0x3ff8;
  return;
}

/* @k10d write_masked_value_to_dat_40040324 @ 0x1044550a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_dat_40040324(uint32_t param_1,ushort param_2)

{
  _DAT_40040324 = param_2 & 0x3ffc;
  return;
}

/* @k10d write_masked_value_to_40040326 @ 0x1044551a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_40040326(uint32_t param_1,ushort param_2)

{
  _DAT_40040326 = param_2 & 0x3ffc;
  return;
}

/* @k10d display_write_layer_b_base @ 0x1044552a
 * name: verified (structural evidence: decomp: _DAT_40040328 = param_2 & 0x3ffffff0)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes the layer B frame base register 0x40040328 (address & 0x3ffffff0).
 * summary:
 *   VERIFIED: decomp: _DAT_40040328 = param_2 & 0x3ffffff0
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void display_write_layer_b_base(uint32_t param_1,uint param_2)

{
  _DAT_40040328 = param_2 & 0x3ffffff0;
  return;
}

/* @k10d write_display_layer_b_cb_offset @ 0x1044553c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_display_layer_b_cb_offset(uint32_t param_1,uint param_2)

{
  _DAT_4004032c = param_2 & 0x3ffffff0;
  return;
}

/* @k10d write_display_layer_c_base @ 0x1044554e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_display_layer_c_base(uint32_t param_1,uint param_2)

{
  _DAT_40040330 = param_2 & 0x3ffffff0;
  return;
}

/* @k10d write_display_layer_b_alpha_base @ 0x10445560
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_display_layer_b_alpha_base(uint32_t param_1,uint param_2)

{
  _DAT_40040334 = param_2 & 0x3ffffff0;
  return;
}

/* @k10d write_masked_value_to_dat_40040338 @ 0x10445572
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_dat_40040338(uint32_t param_1,ushort param_2)

{
  _DAT_40040338 = param_2 & 0x7fff;
  return;
}

/* @k10d write_masked_value_to_mmio_10445582 @ 0x10445582
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_mmio_10445582(uint32_t param_1,ushort param_2)

{
  _DAT_4004033a = param_2 & 0x3fe;
  return;
}

/* @k10d write_masked_value_to_mmio_10445592 @ 0x10445592
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_mmio_10445592(uint32_t param_1,ushort param_2)

{
  _DAT_40040380 = param_2 & 0xc002;
  return;
}

/* @k10d write_two_bytes_to_mmio_104455e4 @ 0x104455e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_mmio_104455e4(uint32_t param_1,uint16_t param_2)

{
  _DAT_40040390 = param_2;
  return;
}

/* @k10d write_two_bytes_to_mmio_104455ee @ 0x104455ee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_mmio_104455ee(uint32_t param_1,uint16_t param_2)

{
  _DAT_40040392 = param_2;
  return;
}

/* @k10d write_two_bytes_to_mmio_104455f8 @ 0x104455f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_mmio_104455f8(uint32_t param_1,uint16_t param_2)

{
  _DAT_40040394 = param_2;
  return;
}

/* @k10d write_two_bytes_to_mmio_10445602 @ 0x10445602
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value to the memory-mapped address 0x40040396.
 * summary:
 *   Stores the 16-bit parameter param_2 into the global variable _DAT_40040396, which
 *   corresponds to the MMIO address 0x40040396. The function takes an unused 32-bit
 *   parameter param_1. No other side effects or callees are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_mmio_10445602(uint32_t param_1,uint16_t param_2)

{
  _DAT_40040396 = param_2;
  return;
}

/* @k10d write_two_bytes_to_mmio_1044560c @ 0x1044560c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_mmio_1044560c(uint32_t param_1,uint16_t param_2)

{
  _DAT_40040398 = param_2;
  return;
}

/* @k10d write_two_bytes_to_mmio_10445616 @ 0x10445616
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_mmio_10445616(uint32_t param_1,uint16_t param_2)

{
  _DAT_4004039a = param_2;
  return;
}

/* @k10d write_two_bytes_to_mmio_10445620 @ 0x10445620
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value to the memory-mapped address 0x4004039c.
 * summary:
 *   Stores the 16-bit parameter param_2 into the global variable _DAT_4004039c, which
 *   corresponds to the MMIO address 0x4004039c. The function takes no other actions and
 *   returns immediately. The specific hardware register or subsystem controlled by this
 *   address is not identified in the provided brief or pseudocode.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_mmio_10445620(uint32_t param_1,uint16_t param_2)

{
  _DAT_4004039c = param_2;
  return;
}

/* @k10d write_two_bytes_to_mmio_1044562a @ 0x1044562a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_mmio_1044562a(uint32_t param_1,uint16_t param_2)

{
  _DAT_4004039e = param_2;
  return;
}

/* @k10d write_two_bytes_to_mmio_10445634 @ 0x10445634
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value to the memory-mapped address 0x400403a0.
 * summary:
 *   The function stores the 16-bit parameter param_2 into the global variable
 *   _DAT_400403a0, which corresponds to the memory address 0x400403a0. This address is not
 *   listed in the verified memory regions of the project brief, so the specific hardware
 *   block or register role is unknown. The function takes a second parameter param_1 which
 *   is unused in the visible pseudocode.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_mmio_10445634(uint32_t param_1,uint16_t param_2)

{
  _DAT_400403a0 = param_2;
  return;
}

/* @k10d write_two_bytes_to_mmio_1044563e @ 0x1044563e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_mmio_1044563e(uint32_t param_1,uint16_t param_2)

{
  _DAT_400403a2 = param_2;
  return;
}

/* @k10d write_two_bytes_to_mmio_10445648 @ 0x10445648
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_mmio_10445648(uint32_t param_1,uint16_t param_2)

{
  _DAT_400403a4 = param_2;
  return;
}

/* @k10d write_two_bytes_to_mmio_10445652 @ 0x10445652
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_mmio_10445652(uint32_t param_1,uint16_t param_2)

{
  _DAT_400403a6 = param_2;
  return;
}

/* @k10d write_two_bytes_to_mmio_1044565c @ 0x1044565c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value to the memory-mapped address 0x400403a8.
 * summary:
 *   Stores the 16-bit parameter param_2 into the global variable _DAT_400403a8, which
 *   corresponds to the MMIO address 0x400403a8. The function takes an unused 32-bit
 *   parameter param_1. No other side effects or callees are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_mmio_1044565c(uint32_t param_1,uint16_t param_2)

{
  _DAT_400403a8 = param_2;
  return;
}

/* @k10d write_two_bytes_to_mmio_10445666 @ 0x10445666
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value to the memory-mapped address 0x400403aa.
 * summary:
 *   Stores the 16-bit parameter param_2 into the global variable _DAT_400403aa, which
 *   corresponds to the MMIO address 0x400403aa. The function takes no other actions and
 *   returns immediately. The specific role of this register is not determinable from the
 *   provided pseudocode and brief.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_mmio_10445666(uint32_t param_1,uint16_t param_2)

{
  _DAT_400403aa = param_2;
  return;
}

/* @k10d write_two_bytes_to_mmio_10445670 @ 0x10445670
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_mmio_10445670(uint32_t param_1,uint16_t param_2)

{
  _DAT_400403ac = param_2;
  return;
}

/* @k10d write_two_bytes_to_mmio_1044567a @ 0x1044567a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_two_bytes_to_mmio_1044567a(uint32_t param_1,uint16_t param_2)

{
  _DAT_400403ae = param_2;
  return;
}

/* @k10d write_bits_10_11_to_4004038c @ 0x10445684
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes the value of param_2 masked with 0xfc0 to the memory location 0x4004038c.
 * summary:
 *   The function takes two parameters, ignores the first, and stores the second parameter
 *   masked with 0xfc0 into the global address 0x4004038c. The address 0x4004038c is not
 *   listed in the project brief's verified memory regions, so its specific hardware role is
 *   unknown. No other side effects or callees are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_bits_10_11_to_4004038c(uint32_t param_1,ushort param_2)

{
  _DAT_4004038c = param_2 & 0xfc0;
  return;
}

/* @k10d write_masked_byte_to_mmio @ 0x10445694
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_byte_to_mmio(uint32_t param_1,ushort param_2)

{
  _DAT_4004038e = param_2 & 0xffe;
  return;
}

/* @k10d write_high_bits_to_mmio @ 0x10445722
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes the upper two bits of a 16-bit value to a memory-mapped I/O location.
 * summary:
 *   The function masks param_2 with 0xc000 to extract bits 14 and 15, then stores the
 *   result to the global DAT_400403d0. No other operations or side effects are present. The
 *   role of DAT_400403d0 is not determinable from the provided information.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_high_bits_to_mmio(uint32_t param_1,ushort param_2)

{
  _DAT_400403d0 = param_2 & 0xc000;
  return;
}

/* @k10d store_param2_to_dat_400403d4 @ 0x10445732
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void store_param2_to_dat_400403d4(uint32_t param_1,uint16_t param_2)

{
  _DAT_400403d4 = param_2;
  return;
}

/* @k10d FUN_1044573c @ 0x1044573c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_param2_to_dat_400403d4 0x10445732)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1044573c(uint32_t param_1,uint param_2)

{
  DAT_400403dc = param_2 & 0xc0ffffff;
  return;
}

/* @k10d write_masked_value_to_400403e0 @ 0x1044574e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a masked version of param_2 to the global DAT_400403e0.
 * summary:
 *   The function takes two parameters, masks the second with 0xc0ffffff, and stores the
 *   result in the global variable DAT_400403e0. The first parameter is unused. No other
 *   side effects or callees are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_400403e0(uint32_t param_1,uint param_2)

{
  _DAT_400403e0 = param_2 & 0xc0ffffff;
  return;
}

/* @k10d write_low_sixteen_bits_to_ram_10445760 @ 0x10445760
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Stores the lower 16 bits of param_2 into the global variable uRam400403d6.
 * summary:
 *   The function masks the 16-bit parameter param_2 with 0x3f3f and writes the result to
 *   the global variable uRam400403d6. It has no callees and performs no other operations.
 *   The role of uRam400403d6 is not determinable from the provided pseudocode.
 * @end */

void write_low_sixteen_bits_to_ram_10445760(uint32_t param_1,ushort param_2)

{
  uRam400403d6 = param_2 & 0x3f3f;
  return;
}

/* @k10d write_low_sixteen_bits_to_ram_10445770 @ 0x10445770
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Stores the lower 16 bits of param_2 into the global variable uRam400403d8.
 * summary:
 *   The function masks the 16-bit parameter param_2 with 0x3f3f and writes the result to
 *   the global variable uRam400403d8. It has no callees and performs no other operations.
 *   The role of uRam400403d8 is not determinable from the provided pseudocode.
 * @end */

void write_low_sixteen_bits_to_ram_10445770(uint32_t param_1,ushort param_2)

{
  uRam400403d8 = param_2 & 0x3f3f;
  return;
}

/* @k10d write_masked_value_to_ram @ 0x10445780
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void write_masked_value_to_ram(uint32_t param_1,ushort param_2)

{
  uRam400403da = param_2 & 0x3f3f;
  return;
}

/* @k10d read_masked_register_40040308 @ 0x1044580e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the value of memory-mapped register 0x40040308 with the lower 4 bits cleared.
 * summary:
 *   The function reads a 32-bit value from the global address 0x40040308 and applies a
 *   bitwise AND with 0x3ffffff0. This operation masks out the four least significant bits
 *   of the register value before returning it. No other side effects or function calls are
 *   present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint read_masked_register_40040308(uint32_t param_x0)

{
  return _DAT_40040308 & 0x3ffffff0;
}

/* @k10d read_dat_40040328_masked @ 0x104458e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint read_dat_40040328_masked(void)

{
  return _DAT_40040328 & 0xffffff0;
}

/* @k10d FUN_10445b00 @ 0x10445b00
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after read_dat_40040328_masked 0x104458e6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10445b00(uint32_t param_x0)

{
  uint16_t uVar1;
  
  uVar1 = DAT_400403d4;
  return uVar1;
}
