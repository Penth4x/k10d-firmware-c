#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"

/* @k10d cls_105a22e4_new @ 0x10451b9e
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a22e4; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a22e4 (vtable 0x105a22e4, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105a22e4; returns param_1
 * @end */

cls_1059e2e0 * cls_105a22e4_new(cls_105a22e4 *param_1)

{
  if ((param_1 != (cls_105a22e4 *)0x0) ||
     (param_1 = (cls_105a22e4 *)heap_alloc((void *)0x10), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105a22e4/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105a2314/*ROM*/;
  }
  return (cls_1059e2e0 *)param_1;
}

/* @k10d cls_105a22e4_delete @ 0x10451bde
 * name: verified (structural evidence: stores vtable 0x105a22e4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a22e4 (vtable 0x105a22e4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a22e4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a22e4_delete(cls_105a22e4 *param_1,uint param_2)

{
  if (param_1 != (cls_105a22e4 *)0x0) {
    param_1->field_0x4 = 0x105a22e4/*ROM*/;
    ((uint32_t *)&((param_1->field_0x8)))[0] = 0x105a2314/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105a22e4_vslot2_stub @ 0x10451c20
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Virtual method slot 2 of cls_105a22e4 that unconditionally returns 1.
 * summary:
 *   The function body is a single `return 1;` with no arguments, no memory accesses, and no
 *   callees. It is identified as virtual slot 2 of class cls_105a22e4 (vtable 0x105a22e4).
 *   The constant return value suggests a default or no-op implementation, but the specific
 *   semantic role (e.g., a query, enable flag, or status check) cannot be determined from
 *   the code alone.
 * @end */

uint32_t cls_105a22e4_vslot2_stub(void)

{
  return 1;
}

/* @k10d cls_105a22e4_slot3_stub @ 0x10451c24
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Virtual method slot 3 of cls_105a22e4 that unconditionally returns 1.
 * summary:
 *   The function body is a single `return 1;` with no arguments, no callees, and no side
 *   effects. It is the third virtual slot of class cls_105a22e4 (vtable 0x105a22e4),
 *   sitting between slot 2 (0x10451c20) and the image-processor start wrapper (0x10451c3a).
 *   The constant return value 1 likely signals a default/unsupported or 'true' status to
 *   the caller, but the specific semantic role cannot be determined from the code alone.
 * @end */

uint32_t cls_105a22e4_slot3_stub(void)

{
  return 1;
}

/* @k10d empty_stub_10451c28 @ 0x10451c28
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after cls_105a22e4_slot3_stub 0x10451c24)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10451c28(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_virtual_slot_two_on_member_10451c2a @ 0x10451c2a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 2 of the object stored at offset 8 of the given object
 *   pointer.
 * summary:
 *   Takes an object pointer in param_1, loads the member at offset 8, and dispatches to
 *   virtual slot 2 of class cls_1059e408 via irq_source_slot_dispatch. This is a one-line
 *   wrapper that forwards a virtual call to an embedded sub-object. No other side effects
 *   are visible.
 * @end */

void call_virtual_slot_two_on_member_10451c2a(cls_105a22e4 *param_1,uint32_t param_2)

{
  irq_source_slot_dispatch((IrqSourceSlot *)&param_1->field_0x8,param_2);
  return;
}

/* @k10d imgp_c_start @ 0x10451c3a
 * name: verified (structural evidence: d313: register write; 0x104fe976 enables completion bit 0x08 before calling it)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Start (bit 14) / stop operation engine C of the image processor (control 0x400600c0).
 * summary:
 *   VERIFIED: d313: register write; 0x104fe976 enables completion bit 0x08 before calling
 *   it
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void imgp_c_start(uint32_t param_1,int param_2)

{
  uint16_t uMmio;   /* the register value: built here, stored once (as stock) */
  uMmio = _DAT_400600c0 & 199;
  if (param_2 != 0) {
    uMmio = uMmio | 0x4000;
  }
  _DAT_400600c0 = uMmio;
  return;
}

/* @k10d set_engine_c_mode_bits @ 0x10451c80
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes the lower 14 bits of param_2 into the image processor engine C control register
 *   at 0x400600c0.
 * summary:
 *   The function performs a read-modify-write on the MMIO control register at 0x400600c0,
 *   masking out the lower 14 bits and inserting the value from param_2. It preserves the
 *   upper 2 bits (0xc000), which likely correspond to start/stop or other high-priority
 *   control flags managed by neighboring functions like imgp_c_start. This function is
 *   called by imgp_c_program_and_start to configure the engine C mode before starting the
 *   operation.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_engine_c_mode_bits(uint32_t param_1,ushort param_2)

{
  _DAT_400600c0 = _DAT_400600c0 & 0xc000 | param_2;
  return;
}

/* @k10d write_imgp_c_program_mask @ 0x10451ca6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes a masked 13-bit value to the image processor C program register at 0x400600c2.
 * summary:
 *   The function takes a 16-bit parameter, masks it with 0x1ff8 to isolate bits 3-15, and
 *   stores the result to the MMIO address 0x400600c2. This address is adjacent to the image
 *   processor C control register (0x400600c0) used by the verified function imgp_c_start.
 *   The caller imgp_c_program_and_start uses this to configure the program engine before
 *   starting it.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_imgp_c_program_mask(uint32_t param_1,ushort param_2)

{
  _DAT_400600c2 = param_2 & 0x1ff8;
  return;
}

/* @k10d write_engine_c_control_word @ 0x10451cc8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes a masked 16-bit control value to the image processor engine C control register
 *   at 0x400600c4.
 * summary:
 *   The function takes a 16-bit parameter, masks it with 0xffe to clear bit 1, and stores
 *   the result to the MMIO address 0x400600c4. This address is adjacent to the verified
 *   engine C control register at 0x400600c0, suggesting it configures a specific status or
 *   control bit for the image processor engine C. The caller imgp_c_program_and_start uses
 *   this to set up the engine before starting it.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_engine_c_control_word(uint32_t param_1,ushort param_2)

{
  _DAT_400600c4 = param_2 & 0xffe;
  return;
}

/* @k10d write_engine_c_status_bits @ 0x10451cea
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes a masked subset of a 16-bit value to the image processor engine C status/control
 *   register at 0x400600c6.
 * summary:
 *   The function masks param_2 with 0x1ff0 (bits 4-11) and stores the result to MMIO
 *   address 0x400600c6. This address is adjacent to the engine C control register
 *   (0x400600c0) used by the verified function imgp_c_start. The caller is
 *   imgp_c_program_and_start, which programs and starts the image processor engine C. The
 *   function has no callees and performs a single MMIO write.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_engine_c_status_bits(uint32_t param_1,ushort param_2)

{
  _DAT_400600c6 = param_2 & 0x1ff0;
  return;
}

/* @k10d write_masked_value_to_mmio_10451cfa @ 0x10451cfa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes a masked 16-bit value to the MMIO address 0x400600c8.
 * summary:
 *   The function takes a 16-bit parameter, masks it with 0x1ff0, and stores the result to
 *   the global variable _DAT_400600c8. This address falls within the 0x40060000..0x4006003f
 *   range described in the brief as a byte-addressed GPIO/key port, though 0x400600c8 is
 *   slightly outside that specific range. The caller is imgp_c_program_and_start,
 *   suggesting this is part of configuring the image processor engine C.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_mmio_10451cfa(uint32_t param_1,ushort param_2)

{
  _DAT_400600c8 = param_2 & 0x1ff0;
  return;
}

/* @k10d write_masked_value_to_gpio_port_10451d0a @ 0x10451d0a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_gpio_port_10451d0a(uint32_t param_1,ushort param_2)

{
  _DAT_400600ca = param_2 & 0x1ff0;
  return;
}

/* @k10d write_masked_value_to_gpio_port_10451d1a @ 0x10451d1a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_gpio_port_10451d1a(uint32_t param_1,uint param_2)

{
  _DAT_400600cc = param_2 & 0x3ffffff0;
  return;
}

/* @k10d write_masked_value_to_gpio_port_10451d3e @ 0x10451d3e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_gpio_port_10451d3e(uint32_t param_1,uint param_2)

{
  _DAT_400600d0 = param_2 & 0x3ffffff0;
  return;
}

/* @k10d write_masked_value_to_gpio_port_10451d62 @ 0x10451d62
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_masked_value_to_gpio_port_10451d62(uint32_t param_1,uint param_2)

{
  _DAT_400600d4 = param_2 & 0x3ffffff0;
  return;
}

/* @k10d map_mode_index_to_gpio_value @ 0x10451d86
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void map_mode_index_to_gpio_value(uint32_t param_1,int param_2)

{
  uint16_t uMmio;   /* the register value: built here, stored once (as stock) */
  uMmio = 0;
  if (param_2 == 0) {
    uMmio = 0;
  }
  else if (param_2 == 1) {
    uMmio = 2;
  }
  else if (param_2 == 2) {
    uMmio = 3;
  }
  else if (param_2 == 3) {
    uMmio = 1;
  }
  _DAT_400600d8 = uMmio;
  return;
}

/* @k10d write_12bit_field_to_gpio_port_10451de0 @ 0x10451de0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_12bit_field_to_gpio_port_10451de0(uint32_t param_1,ushort param_2)

{
  _DAT_400600da = param_2 & 0xfff;
  return;
}

/* @k10d write_12bit_field_to_gpio_port_10451e02 @ 0x10451e02
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_12bit_field_to_gpio_port_10451e02(uint32_t param_1,ushort param_2)

{
  _DAT_400600e2 = param_2 & 0xfff;
  return;
}

/* @k10d write_four_mmio_values @ 0x10451e24
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_four_mmio_values(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4,ushort param_5)

{
  _DAT_400600da = param_2 & 0xfff;
  _DAT_400600dc = param_3 & 0xfff;
  _DAT_400600de = param_4 & 0xfff;
  _DAT_400600e0 = param_5 & 0xfff;
  return;
}

/* @k10d write_four_12bit_fields_to_mmio @ 0x10451e80
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_four_12bit_fields_to_mmio(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4,ushort param_5)

{
  _DAT_400600e2 = param_2 & 0xfff;
  _DAT_400600e4 = param_3 & 0xfff;
  _DAT_400600e6 = param_4 & 0xfff;
  _DAT_400600e8 = param_5 & 0xfff;
  return;
}

/* @k10d write_key_port_low_bits @ 0x10451edc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes the lower 12 bits of param_2 to the byte-addressed GPIO/key port at 0x400600ea.
 * summary:
 *   The function masks param_2 with 0xfff and stores the result to DAT_400600ea, which
 *   corresponds to the GPIO/key port region (0x40060000..0x4006003f) described in the
 *   brief. It has no callees and performs a single MMIO store. The caller
 *   imgp_c_program_and_start suggests this may be part of a program engine control
 *   sequence, but the function itself only manipulates the key/GPIO port.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_key_port_low_bits(uint32_t param_1,ushort param_2)

{
  _DAT_400600ea = param_2 & 0xfff;
  return;
}

/* @k10d write_keypad_port_low_bits @ 0x10451efe
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes the lower 12 bits of param_2 to the byte-addressed GPIO/key port at 0x400600ec.
 * summary:
 *   The function masks param_2 with 0xfff and stores the result into the global
 *   DAT_400600ec, which corresponds to the MMIO region 0x40060000..0x4006003f identified as
 *   the byte-addressed GPIO/key port. It has no callees and performs a single memory write.
 *   The caller imgp_c_program_and_start suggests this may be part of a control sequence,
 *   but the specific role within that context is not determinable from this function alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_keypad_port_low_bits(uint32_t param_1,ushort param_2)

{
  _DAT_400600ec = param_2 & 0xfff;
  return;
}

/* @k10d set_gpio_key_port_bit_10451f20 @ 0x10451f20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_gpio_key_port_bit_10451f20(uint32_t param_1,int param_2)

{
  _DAT_400600f0 = (ushort)(param_2 != 0);
  return;
}

/* @k10d set_gpio_key_port_bit_10451f46 @ 0x10451f46
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_gpio_key_port_bit_10451f46(uint32_t param_1,int param_2)

{
  _DAT_400600f2 = (ushort)(param_2 != 0);
  return;
}

/* @k10d FUN_10451f6c @ 0x10451f6c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_gpio_key_port_bit_10451f46 0x10451f46)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t FUN_10451f6c(uint32_t param_x0)

{
  uint16_t uVar1;
  
  uVar1 = DAT_400600f4;
  return uVar1;
}

/* @k10d FUN_10451f76 @ 0x10451f76
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_gpio_key_port_bit_10451f46 0x10451f46)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
ushort FUN_10451f76(uint32_t param_x0)

{
  ushort uVar1;
  
  uVar1 = DAT_400600f6;
  return uVar1 & 1;
}

/* @k10d write_keypad_port_bytes @ 0x10451f86
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes four masked bytes from a ushort array into the byte-addressed GPIO/key port at
 *   0x400600f8.
 * summary:
 *   If param_2 is non-NULL, the function stores the low 7 bits of param_2[0] at 0x400600f8
 *   and the low 6 bits of param_2[1..3] at 0x400600fa, 0x400600fc, and 0x400600fe. These
 *   addresses fall within the 0x40060000..0x4006003f GPIO/key port region described in the
 *   brief, though the specific offset 0xf8 is outside that stated range. No callees are
 *   invoked; the function performs direct MMIO writes only.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void write_keypad_port_bytes(uint32_t param_1,ushort *param_2)

{
  if (param_2 != (ushort *)0x0) {
    _DAT_400600f8 = *param_2 & 0x7f;
    _DAT_400600fa = param_2[1] & 0x3f;
    _DAT_400600fc = param_2[2] & 0x3f;
    _DAT_400600fe = param_2[3] & 0x3f;
  }
  return;
}
