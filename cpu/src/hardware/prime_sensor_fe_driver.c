/* Target #101 Phase B: PrimeSensorFeDriver (cls_105a1f0c, 0x14 B, 59 typed methods).
 * Milbeaut PRIME 0x40128100..0x401283xx sensor readout/FE MMIO controller.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"
#include "prime_sensor_fe_driver.h"

/* @k10d cls_105a1f0c_new @ 0x1044d4f6
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105a1f0c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a1f0c (vtable 0x105a1f0c, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105a1f0c; returns param_1
 * @end */
PrimeSensorFeDriver *prime_sensor_fe_new(PrimeSensorFeDriver *self)
{
  if ((self != (PrimeSensorFeDriver *)0x0) ||
     (self = (PrimeSensorFeDriver *)heap_alloc((void *)sizeof(PrimeSensorFeDriver)), self != (PrimeSensorFeDriver *)0x0)) {
    irq_source_driver_base_new(&self->base);
    self->base.base.vtable = 0x105a1f0c/*ROM*/;
    self->base.irq_slot.vtable = 0x105a1f3c/*ROM*/;
  }
  return self;
}
/* @k10d cls_105a1f0c_delete @ 0x1044d536
 * name: verified (structural evidence: stores vtable 0x105a1f0c to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a1f0c (vtable 0x105a1f0c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a1f0c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void prime_sensor_fe_delete(PrimeSensorFeDriver *self, uint flags)
{
  if (self != (PrimeSensorFeDriver *)0x0) {
    self->base.base.vtable = 0x105a1f0c/*ROM*/;
    self->base.irq_slot.vtable = 0x105a1f3c/*ROM*/;
    irq_source_driver_base_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
/* @k10d return_true_stub_1044d578 @ 0x1044d578
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 with no side effects.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is virtual method slot 2
 *   of class cls_105a1f0c, which derives from cls_1059e2e0. No callees are present, and no
 *   memory accesses or state modifications occur.
 * @end */

uint32_t prime_sensor_fe_init_noop(void)

{
  return 1;
}

/* @k10d return_true_stub_1044d57c @ 0x1044d57c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a trivial stub that returns 1. It is virtual method slot 3 of class
 *   cls_105a1f0c. No side effects or callees are present.
 * @end */

uint32_t prime_sensor_fe_start_noop(void)

{
  return 1;
}

/* @k10d empty_stub_1044d580 @ 0x1044d580
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_true_stub_1044d57c 0x1044d57c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t prime_sensor_fe_shutdown_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_virtual_slot_two_on_offset_field @ 0x1044d582
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 2 on the object pointer stored at param_1+8.
 * summary:
 *   The function takes a single pointer argument and immediately calls
 *   irq_source_slot_dispatch with the value at offset 8 of that argument.
 *   irq_source_slot_dispatch is a verified virtual method slot 2 of class cls_1059e408. No
 *   other operations, side effects, or state modifications are performed.
 * @end */
void prime_sensor_fe_dispatch_irq(PrimeSensorFeDriver *self, uint32_t irq_arg)
{
  irq_source_slot_dispatch(&self->base.irq_slot, irq_arg);
  return;
}
/* @k10d FUN_1044d592 @ 0x1044d592
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 74 bytes)
 * unit: 126_companion_spi_driver (address-natural: after call_virtual_slot_two_on_offset_field 0x1044d582)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8102(uint32_t param_1,int param_2)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = 0;
  if (param_2 == 0) {
    uVar2 = 0;
  }
  else if (param_2 == 1) {
    uVar2 = 0x8000;
  }
  else if (param_2 == 2) {
    uVar2 = 0xc000;
  }
  else if (param_2 == 3) {
    uVar2 = 0x4000;
  }
  uVar1 = DAT_40128102;
  DAT_40128102 = uVar1 & 0x30 | uVar2;
  return;
}

/* @k10d FUN_1044d618 @ 0x1044d618
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 126_companion_spi_driver (address-natural: after call_virtual_slot_two_on_offset_field 0x1044d582)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8102_2(uint32_t param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40128102;
  DAT_40128102 = uVar1 & 0xc000 | param_2;
  return;
}

/* @k10d set_bit14_in_dat_40128100 @ 0x1044d670
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8100(uint32_t param_1,int param_2)

{
  uint16_t uMmio;   /* the register value: built here, stored once (as stock) */
  uMmio = _DAT_40128100 & 0x30;
  if (param_2 != 0) {
    uMmio = uMmio | 0x4000;
  }
  _DAT_40128100 = uMmio;
  return;
}

/* @k10d FUN_1044d6bc @ 0x1044d6bc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 70 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_bit14_in_dat_40128100 0x1044d670)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8100_2(uint32_t param_1,int param_2)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = 0x20;
  if (param_2 == 0) {
    uVar2 = 0;
  }
  else if (param_2 == 2) {
    uVar2 = 0x10;
  }
  else if (param_2 == 4) {
    uVar2 = 0x20;
  }
  else if (param_2 == 7) {
    uVar2 = 0x30;
  }
  uVar1 = DAT_40128100;
  DAT_40128100 = uVar1 & 0xc000 | uVar2;
  return;
}

/* @k10d write_masked_value_to_dat_40128104 @ 0x1044d734
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes the lower 30 bits of param_2 to the global variable at 0x40128104.
 * summary:
 *   The function masks the second argument with 0x3fffffff and stores the result in the
 *   global variable _DAT_40128104. It has no callees and performs no other operations. The
 *   role of the global variable is not determinable from the provided pseudocode.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8104(uint32_t param_1,uint param_2)

{
  _DAT_40128104 = param_2 & 0x3fffffff;
  return;
}

/* @k10d set_bits_8_10_of_dat_40128108 @ 0x1044d758
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8108(uint32_t param_1,ushort param_2)

{
  _DAT_40128108 = _DAT_40128108 & 0x700 | param_2;
  return;
}

/* @k10d FUN_1044d78c @ 0x1044d78c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_bits_8_10_of_dat_40128108 0x1044d758)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8108_2(uint32_t param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40128108;
  DAT_40128108 = uVar1 & 7 | param_2 << 8;
  return;
}

/* @k10d write_masked_value_to_dat_1044d7c4 @ 0x1044d7c4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Stores the lower 12 bits of param_2 into global DAT_4012810a.
 * summary:
 *   The function masks the input parameter param_2 with 0x7ff0 and writes the result to the
 *   global variable DAT_4012810a. No other operations or side effects are present in the
 *   pseudocode. The role of DAT_4012810a is not determinable from the provided code.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_810a(uint32_t param_1,ushort param_2)

{
  _DAT_4012810a = param_2 & 0x7ff0;
  return;
}

/* @k10d FUN_1044d7e6 @ 0x1044d7e6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_masked_value_to_dat_1044d7c4 0x1044d7c4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_810c(uint32_t param_1,short param_2,short param_3)

{
  DAT_4012810c = param_2 << 0xc | param_3 << 6;
  return;
}

/* @k10d FUN_1044d81e @ 0x1044d81e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_masked_value_to_dat_1044d7c4 0x1044d7c4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_810e(uint32_t param_1,ushort param_2)

{
  DAT_4012810e = param_2 & 0x1f;
  return;
}

/* @k10d FUN_1044d83c @ 0x1044d83c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_masked_value_to_dat_1044d7c4 0x1044d7c4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8110(uint32_t param_1,ushort param_2)

{
  DAT_40128110 = param_2 & 0x1fff;
  return;
}

/* @k10d set_flag_at_40128302 @ 0x1044d85e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a boolean (param_2 != 0) to the 16-bit location 0x40128302.
 * summary:
 *   The function stores the result of testing param_2 for non-zero into the global
 *   DAT_40128302, truncated to 16 bits. No other side effects or callees are present. The
 *   role of DAT_40128302 is not determinable from the provided pseudocode or brief.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8302(uint32_t param_1,int param_2)

{
  _DAT_40128302 = (ushort)(param_2 != 0);
  return;
}

/* @k10d set_dat_40128200_flag @ 0x1044d882
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes 0x4000 or 0 to the global DAT_40128200 based on whether param_2 is zero.
 * summary:
 *   The function takes two parameters but only uses param_2 as a boolean condition. If
 *   param_2 is 0, it clears the global DAT_40128200; otherwise, it sets it to 0x4000. No
 *   other side effects or callees are present. The role of DAT_40128200 is unknown from
 *   this code alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8200(uint32_t param_1,int param_2)

{
  if (param_2 == 0) {
    _DAT_40128200 = 0;
  }
  else {
    _DAT_40128200 = 0x4000;
  }
  return;
}

/* @k10d set_flag_bit_8_in_dat_40128202 @ 0x1044d8b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8202(uint32_t param_1,int param_2)

{
  uint16_t uMmio;   /* the register value: built here, stored once (as stock) */
  uMmio = _DAT_40128202 & 3;
  if (param_2 != 0) {
    uMmio = uMmio | 0x100;
  }
  _DAT_40128202 = uMmio;
  return;
}

/* @k10d set_two_bit_field_in_dat_40128202 @ 0x1044d8fa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8202_2(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = 2;
  if (param_2 != 0) {
    uVar1 = 0;
  }
  if (param_2 == 1) {
    uVar1 = 1;
  }
  _DAT_40128202 = _DAT_40128202 & 0x100 | uVar1;
  return;
}

/* @k10d write_masked_value_to_dat_40128204 @ 0x1044d94a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes the lower 26 bits of param_2 to global DAT_40128204.
 * summary:
 *   The function masks the second argument with 0x3ffffff0 and stores the result in the
 *   global variable DAT_40128204. No other operations or side effects are present. The role
 *   of DAT_40128204 is not determinable from the provided pseudocode.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8204(uint32_t param_1,uint param_2)

{
  _DAT_40128204 = param_2 & 0x3ffffff0;
  return;
}

/* @k10d store_masked_value_to_dat_1044d95c @ 0x1044d95c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8208(uint32_t param_1,uint param_2)

{
  _DAT_40128208 = param_2 & 0x3ffffff0;
  return;
}

/* @k10d store_masked_value_to_dat_1044d96e @ 0x1044d96e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_820c(uint32_t param_1,uint param_2)

{
  _DAT_4012820c = param_2 & 0x3ffffff0;
  return;
}

/* @k10d write_masked_value_to_dat_40128210 @ 0x1044d9b6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Stores the lower 13 bits of param_2 into the global DAT_40128210.
 * summary:
 *   The function masks the 16-bit input param_2 with 0x3fe0 and writes the result to the
 *   global variable DAT_40128210. No other operations or side effects are present. The role
 *   of DAT_40128210 is not determinable from the provided pseudocode.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8210(uint32_t param_1,ushort param_2)

{
  _DAT_40128210 = param_2 & 0x3fe0;
  return;
}

/* @k10d FUN_1044d9d8 @ 0x1044d9d8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_masked_value_to_dat_40128210 0x1044d9b6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8212(uint32_t param_1,ushort param_2,short param_3,ushort param_4)

{
  DAT_40128212 = param_2 & 0x780 | param_3 << 0xd;
  DAT_40128214 = param_4 & 0x7e0;
  return;
}

/* @k10d write_masked_value_to_dat_40128304 @ 0x1044da34
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Stores the lower 30 bits of param_2 into the global variable at 0x40128304.
 * summary:
 *   The function takes two parameters, ignores the first, and writes the second parameter
 *   masked with 0x3fffffff to the global address 0x40128304. No other operations or side
 *   effects are visible in the pseudocode.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8304(uint32_t param_1,uint param_2)

{
  _DAT_40128304 = param_2 & 0x3fffffff;
  return;
}

/* @k10d store_masked_value_to_dat_1044da46 @ 0x1044da46
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8308(uint32_t param_1,uint param_2)

{
  _DAT_40128308 = param_2 & 0x3fffffff;
  return;
}

/* @k10d store_masked_value_to_dat_1044da58 @ 0x1044da58
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_830c(uint32_t param_1,uint param_2)

{
  _DAT_4012830c = param_2 & 0x3fffffff;
  return;
}

/* @k10d FUN_1044dab8 @ 0x1044dab8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8320(uint32_t param_1,ushort param_2)

{
  DAT_40128320 = (param_2 ^ 0xffff) + 1 & 0x7ff;
  return;
}

/* @k10d FUN_1044dad0 @ 0x1044dad0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8322(uint32_t param_1,ushort param_2)

{
  DAT_40128322 = (param_2 ^ 0xffff) + 1 & 0x7ff;
  return;
}

/* @k10d FUN_1044dae8 @ 0x1044dae8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8324(uint32_t param_1,ushort param_2)

{
  DAT_40128324 = (param_2 ^ 0xffff) + 1 & 0x7ff;
  return;
}

/* @k10d FUN_1044db3c @ 0x1044db3c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8326(uint32_t param_1,ushort param_2)

{
  DAT_40128326 = param_2 & 0x7ff;
  return;
}

/* @k10d FUN_1044db4c @ 0x1044db4c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8328(uint32_t param_1,ushort param_2)

{
  DAT_40128328 = param_2 & 0x7ff;
  return;
}

/* @k10d FUN_1044db5c @ 0x1044db5c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_832a(uint32_t param_1,ushort param_2)

{
  DAT_4012832a = param_2 & 0x7ff;
  return;
}

/* @k10d FUN_1044dba2 @ 0x1044dba2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_832c(uint32_t param_1,int param_2,int param_3)

{
  ushort uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 0x100;
  }
  if (param_3 != 0) {
    uVar1 = uVar1 | 1;
  }
  DAT_4012832c = uVar1;
  return;
}

/* @k10d FUN_1044dbf2 @ 0x1044dbf2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_832e(uint32_t param_1,ushort param_2)

{
  DAT_4012832e = param_2 & 0xfff;
  return;
}

/* @k10d FUN_1044dc02 @ 0x1044dc02
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8330(uint32_t param_1,ushort param_2)

{
  DAT_40128330 = param_2 & 0xfff;
  return;
}

/* @k10d FUN_1044dc12 @ 0x1044dc12
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8332(uint32_t param_1,ushort param_2)

{
  DAT_40128332 = param_2 & 0xfff;
  return;
}

/* @k10d FUN_1044dc58 @ 0x1044dc58
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8334(uint32_t param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40128334;
  DAT_40128334 = uVar1 & 0x3d8f | param_2 << 0xe;
  return;
}

/* @k10d FUN_1044dc76 @ 0x1044dc76
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8334_2(uint32_t param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40128334;
  DAT_40128334 = uVar1 & 0xcd8f | param_2 << 0xc;
  return;
}

/* @k10d FUN_1044dc94 @ 0x1044dc94
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8334_3(uint32_t param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40128334;
  DAT_40128334 = uVar1 & 0xf18f | param_2 << 10;
  return;
}

/* @k10d FUN_1044dd18 @ 0x1044dd18
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 64 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8334_4(uint32_t param_1,int param_2,int param_3,ushort param_4)

{
  ushort uVar1;
  
  uVar1 = DAT_40128334;
  uVar1 = uVar1 & 0xfc00;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x100;
  }
  if (param_3 != 0) {
    uVar1 = uVar1 | 0x80;
  }
  DAT_40128334 = param_4 & 0xf | uVar1;
  return;
}

/* @k10d FUN_1044dd92 @ 0x1044dd92
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8336(uint32_t param_1,ushort param_2,ushort param_3)

{
  DAT_40128336 = param_2 & 0xff;
  DAT_40128338 = param_3 & 0xff;
  return;
}

/* @k10d FUN_1044ddaa @ 0x1044ddaa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_833a(uint32_t param_1,ushort param_2,ushort param_3)

{
  DAT_4012833a = param_2 & 0xff;
  DAT_4012833c = param_3 & 0xff;
  return;
}

/* @k10d FUN_1044ddc2 @ 0x1044ddc2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_833e(uint32_t param_1,ushort param_2,ushort param_3)

{
  DAT_4012833e = param_2 & 0xff;
  DAT_40128340 = param_3 & 0xff;
  return;
}

/* @k10d FUN_1044de34 @ 0x1044de34
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8342(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4)

{
  DAT_40128342 = param_2 & 0x1fc;
  DAT_40128344 = param_3 & 0x7c;
  DAT_40128346 = param_4 & 0x7c;
  return;
}

/* @k10d FUN_1044de58 @ 0x1044de58
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_8348(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4)

{
  DAT_40128348 = param_2 & 0x1fc;
  DAT_4012834a = param_3 & 0x7c;
  DAT_4012834c = param_4 & 0x7c;
  return;
}

/* @k10d FUN_1044de7c @ 0x1044de7c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_sensor_fe_set_reg_834e(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4)

{
  DAT_4012834e = param_2 & 0x1fc;
  DAT_40128350 = param_3 & 0x7c;
  DAT_40128352 = param_4 & 0x7c;
  return;
}

/* @k10d clear_and_set_flag_bits @ 0x1044df66
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8120(uint32_t param_1,int param_2)

{
  uint16_t uMmio;   /* the register value: built here, stored once (as stock) */
  uMmio = _DAT_40128120 & 0x173;
  if (param_2 == 0) {
    uMmio = uMmio | 0x200;
  }
  _DAT_40128120 = uMmio;
  return;
}

/* @k10d clear_and_set_flag_bit_1044df9c @ 0x1044df9c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8120_2(uint32_t param_1,int param_2)

{
  uint16_t uMmio;   /* the register value: built here, stored once (as stock) */
  uMmio = _DAT_40128120 & 0x273;
  if (param_2 == 0) {
    uMmio = uMmio | 0x100;
  }
  _DAT_40128120 = uMmio;
  return;
}

/* @k10d set_bits_4_to_6_of_dat_40128120 @ 0x1044dffe
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Masks bits 4-6 of global DAT_40128120 and replaces them with the lower 3 bits of
 *   param_2.
 * summary:
 *   The function performs a read-modify-write on the global variable DAT_40128120. It
 *   clears bits 4, 5, and 6 (mask 0x303) and sets them to the value of the lower 3 bits of
 *   param_2 shifted left by 4. No other memory locations are accessed and no callees are
 *   invoked. The role of DAT_40128120 is not determinable from the provided context.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8120_3(uint32_t param_1,ushort param_2)

{
  _DAT_40128120 = _DAT_40128120 & 0x303 | (param_2 & 7) << 4;
  return;
}

/* @k10d set_bits_in_dat_40128120 @ 0x1044e03a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8120_4(uint32_t param_1,ushort param_2)

{
  _DAT_40128120 = _DAT_40128120 & 0x370 | param_2;
  return;
}

/* @k10d write_masked_value_to_dat_1044e06e @ 0x1044e06e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes the lower 11 bits of param_2 (defaulting to 1 if zero) to global DAT_40128124.
 * summary:
 *   The function coerces a zero input to 1, masks the result to 11 bits, and stores it as a
 *   ushort in DAT_40128124. No other side effects or callees are present. The role of
 *   DAT_40128124 is not determinable from the provided pseudocode.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8124(uint32_t param_1,int param_2)

{
  if (param_2 == 0) {
    param_2 = 1;
  }
  _DAT_40128124 = (ushort)param_2 & 0x7ff;
  return;
}

/* @k10d write_clamped_value_to_dat_40128126 @ 0x1044e096
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clamps param_2 to a minimum of 5 and writes the lower 11 bits to global DAT_40128126.
 * summary:
 *   The function enforces a minimum value of 5 for param_2, masks it to 11 bits, and stores
 *   the result in the 16-bit global DAT_40128126. No other side effects or callees are
 *   present. The role of DAT_40128126 is not determinable from the provided context.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8126(uint32_t param_1,int param_2)

{
  if (param_2 < 5) {
    param_2 = 5;
  }
  _DAT_40128126 = (ushort)param_2 & 0x7ff;
  return;
}

/* @k10d write_masked_value_to_dat_1044e0be @ 0x1044e0be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8128(uint32_t param_1,ushort param_2)

{
  _DAT_40128128 = param_2 & 0x7ff;
  return;
}

/* @k10d store_masked_value_to_dat_1044e0e0 @ 0x1044e0e0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_812a(uint32_t param_1,ushort param_2)

{
  _DAT_4012812a = param_2 & 0x7fe;
  return;
}

/* @k10d set_dat_40128280_flag @ 0x1044e102
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes either 0 or 0x1000 to the global variable _DAT_40128280 based on the boolean
 *   value of param_2.
 * summary:
 *   The function checks if param_2 is zero. If it is, it sets _DAT_40128280 to 0;
 *   otherwise, it sets it to 0x1000. There are no other side effects or callees. The role
 *   of _DAT_40128280 is unknown.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_sensor_fe_set_reg_8280(uint32_t param_1,int param_2)

{
  if (param_2 == 0) {
    _DAT_40128280 = 0;
  }
  else {
    _DAT_40128280 = 0x1000;
  }
  return;
}

/* @k10d write_two_bytes_to_dat @ 0x1044e12e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Stores a 16-bit value composed of param_2 and param_3 into global DAT_40128282.
 * summary:
 *   The function takes a 16-bit value split into high (param_2) and low (param_3) bytes,
 *   combines them, and writes the result to the global variable DAT_40128282. No other side
 *   effects or callees are present. The role of DAT_40128282 is not determinable from the
 *   provided pseudocode.
 * @end */

void prime_sensor_fe_set_reg_8282(uint32_t param_1,short param_2,ushort param_3)

{
  ushort uVar1;
  
  uVar1 = DAT_40128282;
  DAT_40128282 = uVar1 & 0xff | param_2 << 8;
  uVar1 = DAT_40128282;
  DAT_40128282 = uVar1 & 0xff00 | param_3 & 0xff;
  return;
}
