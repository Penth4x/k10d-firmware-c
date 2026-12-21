/* Target #102 Phase B: PrimeB2yLutDriver (cls_105a2010, 0x14 B, 102 typed methods).
 * Milbeaut PRIME 0x40100000..0x4010c000 Bayer-to-YCbCr & Color LUT/CCM controller.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"
#include "prime_b2y_lut_driver.h"

/* @k10d cls_105a2010_new @ 0x1044e170
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105a2010; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a2010 (vtable 0x105a2010, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105a2010; returns param_1
 * @end */
PrimeB2yLutDriver *prime_b2y_lut_new(PrimeB2yLutDriver *self)
{
  if ((self != (PrimeB2yLutDriver *)0x0) ||
     (self = (PrimeB2yLutDriver *)heap_alloc((void *)sizeof(PrimeB2yLutDriver)), self != (PrimeB2yLutDriver *)0x0)) {
    irq_source_driver_base_new(&self->base);
    self->base.base.vtable = 0x105a2010/*ROM*/;
    self->base.irq_slot.vtable = 0x105a2040/*ROM*/;
  }
  return self;
}
/* @k10d cls_105a2010_delete @ 0x1044e1b0
 * name: verified (structural evidence: stores vtable 0x105a2010 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a2010 (vtable 0x105a2010): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a2010 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void prime_b2y_lut_delete(PrimeB2yLutDriver *self, uint flags)
{
  if (self != (PrimeB2yLutDriver *)0x0) {
    self->base.base.vtable = 0x105a2010/*ROM*/;
    self->base.irq_slot.vtable = 0x105a2040/*ROM*/;
    irq_source_driver_base_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
/* @k10d return_one_stub_1044e1f2 @ 0x1044e1f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t prime_b2y_lut_init_noop(void)

{
  return 1;
}

/* @k10d return_true_stub_1044e1f6 @ 0x1044e1f6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 (true) with no side effects.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is virtual method slot 3
 *   of class cls_105a2010, which derives from cls_1059e2e0. No callees are present, and no
 *   memory or MMIO operations are performed.
 * @end */

uint32_t prime_b2y_lut_start_noop(void)

{
  return 1;
}

/* @k10d empty_stub_1044e1fa @ 0x1044e1fa
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_true_stub_1044e1f6 0x1044e1f6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t prime_b2y_lut_shutdown_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_virtual_slot_two_on_offset_1044e1fc @ 0x1044e1fc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 2 of an object located at param_1 + 8.
 * summary:
 *   The function takes a single pointer argument, adds 8 to it, and passes the result to
 *   irq_source_slot_dispatch. irq_source_slot_dispatch is verified to be virtual method slot 2
 *   of class cls_1059e408. This function acts as a thin wrapper or thunk to dispatch a
 *   virtual call on an object member at offset 8.
 * @end */
void prime_b2y_lut_dispatch_irq(PrimeB2yLutDriver *self, uint32_t irq_arg)
{
  irq_source_slot_dispatch(&self->base.irq_slot, irq_arg);
  return;
}
/* @k10d write_byte_to_mmio_40100000 @ 0x1044e20c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes 0x40 or 0x0 to the memory-mapped location 0x40100000 based on param_2.
 * summary:
 *   The function unconditionally writes 0x40 to the global DAT_40100000 (address
 *   0x40100000). If param_2 is zero, it overwrites that value with 0. No other side effects
 *   or callees are present. The specific hardware role of 0x40100000 is not defined in the
 *   project brief.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_b2y_lut_set_reg_0000(uint32_t param_1,int param_2)

{
  uint16_t uMmio;   /* the register value: built here, stored once (as stock) */
  uMmio = 0x40;
  if (param_2 == 0) {
    uMmio = 0;
  }
  _DAT_40100000 = uMmio;
  return;
}

/* @k10d set_bit15_of_dat_40100002 @ 0x1044e234
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_b2y_lut_set_reg_0002(uint32_t param_1,int param_2)

{
  if (param_2 == 0) {
    _DAT_40100002 = _DAT_40100002 & 0x7fff;
  }
  else {
    _DAT_40100002 = _DAT_40100002 | 0x8000;
  }
  return;
}

/* @k10d set_low_byte_keep_high_bit @ 0x1044e278
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes param_2 into the low 15 bits of the 16-bit register at 0x40100002 while
 *   preserving bit 15.
 * summary:
 *   The function performs a read-modify-write on the 16-bit memory-mapped location
 *   0x40100002. It masks out the lower 15 bits and ORs in the value of param_2, leaving bit
 *   15 (0x8000) unchanged. The first parameter is unused. No callees are invoked.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_b2y_lut_set_reg_0002_2(uint32_t param_1,ushort param_2)

{
  _DAT_40100002 = _DAT_40100002 & 0x8000 | param_2;
  return;
}

/* @k10d FUN_1044e2aa @ 0x1044e2aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 94 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0100(uint32_t param_1,ushort param_2,int param_3)

{
  bool bVar1;
  volatile ushort *puVar2;
  
  puVar2 = (volatile ushort *)0x0;
  if (param_3 == 0) {
    puVar2 = (volatile ushort *)&DAT_40100100;
    bVar1 = false;
  }
  else if (param_3 == 1) {
    puVar2 = (volatile ushort *)&DAT_40100108;
    bVar1 = false;
  }
  else if (param_3 == 2) {
    puVar2 = (volatile ushort *)&DAT_40100110;
    bVar1 = false;
  }
  else if (param_3 == 3) {
    puVar2 = (volatile ushort *)&DAT_40100118;
    bVar1 = false;
  }
  else if (param_3 == 4) {
    puVar2 = (volatile ushort *)&DAT_40100120;
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (!bVar1) {
    *puVar2 = (param_2 ^ 0xffff) + 1 & 0x7ff;
  }
  return;
}

/* @k10d FUN_1044e308 @ 0x1044e308
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 94 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0102(uint32_t param_1,ushort param_2,int param_3)

{
  bool bVar1;
  volatile ushort *puVar2;
  
  puVar2 = (volatile ushort *)0x0;
  if (param_3 == 0) {
    puVar2 = (volatile ushort *)&DAT_40100102;
    bVar1 = false;
  }
  else if (param_3 == 1) {
    puVar2 = (volatile ushort *)&DAT_4010010a;
    bVar1 = false;
  }
  else if (param_3 == 2) {
    puVar2 = (volatile ushort *)&DAT_40100112;
    bVar1 = false;
  }
  else if (param_3 == 3) {
    puVar2 = (volatile ushort *)&DAT_4010011a;
    bVar1 = false;
  }
  else if (param_3 == 4) {
    puVar2 = (volatile ushort *)&DAT_40100122;
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (!bVar1) {
    *puVar2 = (param_2 ^ 0xffff) + 1 & 0x7ff;
  }
  return;
}

/* @k10d FUN_1044e366 @ 0x1044e366
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 94 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0104(uint32_t param_1,ushort param_2,int param_3)

{
  bool bVar1;
  volatile ushort *puVar2;
  
  puVar2 = (volatile ushort *)0x0;
  if (param_3 == 0) {
    puVar2 = (volatile ushort *)&DAT_40100104;
    bVar1 = false;
  }
  else if (param_3 == 1) {
    puVar2 = (volatile ushort *)&DAT_4010010c;
    bVar1 = false;
  }
  else if (param_3 == 2) {
    puVar2 = (volatile ushort *)&DAT_40100114;
    bVar1 = false;
  }
  else if (param_3 == 3) {
    puVar2 = (volatile ushort *)&DAT_4010011c;
    bVar1 = false;
  }
  else if (param_3 == 4) {
    puVar2 = (volatile ushort *)&DAT_40100124;
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (!bVar1) {
    *puVar2 = (param_2 ^ 0xffff) + 1 & 0x7ff;
  }
  return;
}

/* @k10d FUN_1044e3c4 @ 0x1044e3c4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 94 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0106(uint32_t param_1,ushort param_2,int param_3)

{
  bool bVar1;
  volatile ushort *puVar2;
  
  puVar2 = (volatile ushort *)0x0;
  if (param_3 == 0) {
    puVar2 = (volatile ushort *)&DAT_40100106;
    bVar1 = false;
  }
  else if (param_3 == 1) {
    puVar2 = (volatile ushort *)&DAT_4010010e;
    bVar1 = false;
  }
  else if (param_3 == 2) {
    puVar2 = (volatile ushort *)&DAT_40100116;
    bVar1 = false;
  }
  else if (param_3 == 3) {
    puVar2 = (volatile ushort *)&DAT_4010011e;
    bVar1 = false;
  }
  else if (param_3 == 4) {
    puVar2 = (volatile ushort *)&DAT_40100126;
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (!bVar1) {
    *puVar2 = (param_2 ^ 0xffff) + 1 & 0x7ff;
  }
  return;
}

/* @k10d FUN_1044e56a @ 0x1044e56a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0140(uint32_t param_1,ushort param_2)

{
  DAT_40100140 = param_2 & 0x7ff;
  return;
}

/* @k10d FUN_1044e57a @ 0x1044e57a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0142(uint32_t param_1,ushort param_2)

{
  DAT_40100142 = param_2 & 0x7ff;
  return;
}

/* @k10d FUN_1044e58a @ 0x1044e58a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0144(uint32_t param_1,ushort param_2)

{
  DAT_40100144 = param_2 & 0x7ff;
  return;
}

/* @k10d FUN_1044e59a @ 0x1044e59a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0146(uint32_t param_1,ushort param_2)

{
  DAT_40100146 = param_2 & 0x7ff;
  return;
}

/* @k10d FUN_1044e5f2 @ 0x1044e5f2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0300(uint32_t param_1,uint16_t param_2,short param_3,ushort param_4,short param_5,
                 ushort param_6)

{
  DAT_40100300 = param_2;
  DAT_40100302 = param_3 << 8 | param_4;
  DAT_40100304 = param_5 << 0xc | param_6;
  return;
}

/* @k10d FUN_1044e668 @ 0x1044e668
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_ccm_ctrl(uint32_t param_1,uint16_t param_2)

{
  DAT_40100400 = param_2;
  return;
}

/* @k10d FUN_1044e67c @ 0x1044e67c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 136 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_ccm_matrix(uint32_t param_1,ushort *param_2)

{
  DAT_40100402 = *param_2 & 0xfff;
  DAT_40100404 = param_2[1] & 0xfff;
  DAT_40100406 = param_2[2] & 0xfff;
  DAT_40100408 = param_2[3] & 0xfff;
  DAT_4010040a = param_2[4] & 0xfff;
  DAT_4010040c = param_2[5] & 0xfff;
  DAT_4010040e = param_2[6] & 0xfff;
  DAT_40100410 = param_2[7] & 0xfff;
  DAT_40100412 = param_2[8] & 0xfff;
  return;
}

/* @k10d FUN_1044e772 @ 0x1044e772
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0700(uint32_t param_1,short param_2,ushort param_3)

{
  DAT_40100700 = param_2 << 0xc | param_3;
  return;
}

/* @k10d FUN_1044e7ee @ 0x1044e7ee
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 52 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0800(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100800;
  uVar1 = uVar1 & 0xf;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x8000;
  }
  DAT_40100800 = uVar1;
  return;
}

/* @k10d FUN_1044e838 @ 0x1044e838
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0800_2(uint32_t param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100800;
  DAT_40100800 = uVar1 & 0x8000 | param_2 & 0xf;
  return;
}

/* @k10d FUN_1044e870 @ 0x1044e870
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 98 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0802(uint32_t param_1,ushort *param_2)

{
  DAT_40100802 = *param_2 & 0xffc;
  DAT_40100804 = param_2[1] & 0x3fc;
  DAT_40100806 = param_2[2] & 0x3fc;
  DAT_40100808 = param_2[3] & 0x3fc;
  DAT_4010080a = param_2[4] & 0x3fc;
  DAT_4010080c = param_2[5] & 0x3fc;
  return;
}

/* @k10d FUN_1044e930 @ 0x1044e930
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_080e(uint32_t param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_4010080e;
  DAT_4010080e = uVar1 & 0x1f | (param_2 & 0x1f) << 8;
  return;
}

/* @k10d FUN_1044e96e @ 0x1044e96e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_080e_2(uint32_t param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_4010080e;
  DAT_4010080e = uVar1 & 0x1f00 | param_2 & 0x1f;
  return;
}

/* @k10d FUN_1044e9a6 @ 0x1044e9a6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0900(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100900;
  uVar1 = uVar1 & 0x40ff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x8000;
  }
  DAT_40100900 = uVar1;
  return;
}

/* @k10d FUN_1044e9f2 @ 0x1044e9f2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0900_2(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100900;
  uVar1 = uVar1 & 0x80ff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x4000;
  }
  DAT_40100900 = uVar1;
  return;
}

/* @k10d FUN_1044ea3e @ 0x1044ea3e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 114 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0900_3(uint32_t param_1,ushort *param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100900;
  DAT_40100900 = uVar1 & 0xc000 | *param_2 & 0xff;
  DAT_40100902 = param_2[1] & 0x3f;
  DAT_40100904 = param_2[2] & 0x3f;
  DAT_40100906 = param_2[3] & 0x3f;
  DAT_40100908 = param_2[4] & 0x1f;
  DAT_4010090a = param_2[5] & 0x3f;
  return;
}

/* @k10d FUN_1044eb0a @ 0x1044eb0a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0a00(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100a00;
  uVar1 = uVar1 & 0xb00;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x8000;
  }
  DAT_40100a00 = uVar1;
  return;
}

/* @k10d FUN_1044eb56 @ 0x1044eb56
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0a00_2(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100a00;
  uVar1 = uVar1 & 0x8300;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x800;
  }
  DAT_40100a00 = uVar1;
  return;
}

/* @k10d FUN_1044eba2 @ 0x1044eba2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0a00_3(uint32_t param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100a00;
  DAT_40100a00 = uVar1 & 0x8800 | (param_2 & 3) << 8;
  return;
}

/* @k10d FUN_1044ebe2 @ 0x1044ebe2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0a02(uint32_t param_1,ushort param_2)

{
  DAT_40100a02 = param_2 & 0xfff;
  return;
}

/* @k10d FUN_1044ebf2 @ 0x1044ebf2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0a04(uint32_t param_1,ushort param_2)

{
  DAT_40100a04 = param_2 & 0xfff;
  return;
}

/* @k10d FUN_1044ec02 @ 0x1044ec02
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_low_byte_keep_high_bit 0x1044e278)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0a06(uint32_t param_1,ushort param_2)

{
  DAT_40100a06 = param_2 & 0xfff;
  return;
}

/* @k10d set_dat_40100b00_flag @ 0x1044ec48
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_b2y_lut_set_chroma_enable(uint32_t param_1,int param_2)

{
  if (param_2 == 0) {
    _DAT_40100b00 = 0;
  }
  else {
    _DAT_40100b00 = 0x8000;
  }
  return;
}

/* @k10d FUN_1044ec74 @ 0x1044ec74
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 136 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_dat_40100b00_flag 0x1044ec48)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_chroma_matrix(uint32_t param_1,ushort *param_2)

{
  DAT_40100b02 = *param_2 & 0x1ff;
  DAT_40100b04 = param_2[1] & 0x1ff;
  DAT_40100b06 = param_2[2] & 0x1ff;
  DAT_40100b08 = param_2[3] & 0x1ff;
  DAT_40100b0a = param_2[4] & 0x1ff;
  DAT_40100b0c = param_2[5] & 0x1ff;
  DAT_40100b0e = param_2[6] & 0x1ff;
  DAT_40100b10 = param_2[7] & 0x1ff;
  DAT_40100b12 = param_2[8] & 0x1ff;
  return;
}

/* @k10d set_bit15_of_dat_40100d00 @ 0x1044ed80
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears bits 7-10 of DAT_40100d00 and sets bit 15 if param_2 is non-zero.
 * summary:
 *   The function performs a bitwise AND with 0x77 on the global DAT_40100d00, clearing bits
 *   7, 8, 9, and 10. If the second argument is non-zero, it sets bit 15 (0x8000) of the
 *   same global. No other memory locations are accessed and no functions are called. The
 *   role of DAT_40100d00 is not determinable from the provided pseudocode.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_b2y_lut_set_reg_0d00(uint32_t reserved, int enable_bit15)

{
  uint16_t uMmio;   /* the register value: built here, stored once (as stock) */
  /* 0x77 = 0b01110111: clears bits 7,8,9,10 of the 16-bit control word */
  uMmio = _DAT_40100d00 & 0x77;
  if (enable_bit15 != 0) {
    uMmio = uMmio | 0x8000;
  }
  _DAT_40100d00 = uMmio;
  return;
}

/* @k10d write_mmio_control_word @ 0x1044edca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_b2y_lut_set_reg_0d00_2(uint32_t unused_reg, short shifted_field, ushort low_field)
{
  /* Read-modify-write on a 16-bit MMIO register:
   *   preserve bit 15 (0x8000), OR in (shifted_field << 4) and low_field.
   *   unused_reg is passed by callers but never read in the body. */
  _DAT_40100d00 = _DAT_40100d00 & 0x8000 | shifted_field << 4 | low_field;
  return;
}

/* @k10d write_masked_shorts_to_mmio_block @ 0x1044edf2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes 16 masked 16-bit values from two input arrays into a contiguous MMIO region at
 *   0x40100d02.
 * summary:
 *   The function takes two arrays of 8 unsigned shorts (param_2 and param_3) and writes
 *   each element, masked with 0x1fe, to consecutive 16-bit offsets starting at 0x40100d02.
 *   The target address 0x40100d02 is not listed in the project brief's verified memory
 *   regions, so the specific hardware block is unknown. No other side effects or callees
 *   are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_b2y_lut_set_reg_0d02(uint32_t unused_base, ushort *src_a, ushort *src_b)
{
  /* 8 masked halfword stores: src_a[0..7] -> 0x40100d02 .. 0x40100d10 */
  _DAT_40100d02 = *src_a     & 0x1fe;
  _DAT_40100d04 = src_a[1]   & 0x1fe;
  _DAT_40100d06 = src_a[2]   & 0x1fe;
  _DAT_40100d08 = src_a[3]   & 0x1fe;
  _DAT_40100d0a = src_a[4]   & 0x1fe;
  _DAT_40100d0c = src_a[5]   & 0x1fe;
  _DAT_40100d0e = src_a[6]   & 0x1fe;
  _DAT_40100d10 = src_a[7]   & 0x1fe;

  /* 8 masked halfword stores: src_b[0..7] -> 0x40100d12 .. 0x40100d20 */
  _DAT_40100d12 = *src_b     & 0x1fe;
  _DAT_40100d14 = src_b[1]   & 0x1fe;
  _DAT_40100d16 = src_b[2]   & 0x1fe;
  _DAT_40100d18 = src_b[3]   & 0x1fe;
  _DAT_40100d1a = src_b[4]   & 0x1fe;
  _DAT_40100d1c = src_b[5]   & 0x1fe;
  _DAT_40100d1e = src_b[6]   & 0x1fe;
  _DAT_40100d20 = src_b[7]   & 0x1fe;
}

/* @k10d set_bit15_of_dat_40100e00 @ 0x1044eed6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_b2y_lut_set_reg_0e00(uint32_t param_1,int param_2)

{
  uint16_t uMmio;   /* the register value: built here, stored once (as stock) */
  uMmio = _DAT_40100e00 & 0x3333;
  if (param_2 != 0) {
    uMmio = uMmio | 0x8000;
  }
  _DAT_40100e00 = uMmio;
  return;
}

/* @k10d write_low_byte_to_40100e00 @ 0x1044ef22
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes the lower byte of param_2 to memory location 0x40100e00 while preserving the
 *   upper byte.
 * summary:
 *   The function performs a read-modify-write operation on the global variable
 *   _DAT_40100e00. It masks the existing value with 0x8000 to keep the upper byte intact
 *   and ORs in the 16-bit value of param_2. No other side effects or callees are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_b2y_lut_set_reg_0e00_2(uint32_t param_1,ushort param_2)

{
  _DAT_40100e00 = _DAT_40100e00 & 0x8000 | param_2;
  return;
}

/* @k10d FUN_1044ef6a @ 0x1044ef6a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
volatile void * prime_b2y_lut_set_reg_3000(uint32_t param_x0)

{
  return (volatile void *)&DAT_40103000;
}

/* @k10d FUN_1044ef72 @ 0x1044ef72
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
volatile void * prime_b2y_lut_set_reg_4000(uint32_t param_x0)

{
  return (volatile void *)&DAT_40104000;
}

/* @k10d FUN_1044ef7a @ 0x1044ef7a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
volatile void * prime_b2y_lut_set_reg_5000(uint32_t param_x0)

{
  return (volatile void *)&DAT_40105000;
}

/* @k10d FUN_1044ef82 @ 0x1044ef82
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
volatile void * prime_b2y_lut_set_reg_b000(uint32_t param_x0)

{
  return (volatile void *)&DAT_4010b000;
}

/* @k10d FUN_1044ef8a @ 0x1044ef8a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
volatile void * prime_b2y_lut_set_reg_c000(uint32_t param_x0)

{
  return (volatile void *)&DAT_4010c000;
}

/* @k10d FUN_1044efaa @ 0x1044efaa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0200(uint32_t param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100200;
  DAT_40100200 = uVar1 & 0x3f | param_2 << 6;
  return;
}

/* @k10d FUN_1044efd0 @ 0x1044efd0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0200_2(uint32_t param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100200;
  DAT_40100200 = uVar1 & 0xf3 | param_2 << 2;
  return;
}

/* @k10d FUN_1044eff6 @ 0x1044eff6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0200_3(uint32_t param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100200;
  DAT_40100200 = uVar1 & 0xfc | param_2;
  return;
}

/* @k10d FUN_1044f01a @ 0x1044f01a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0200_4(uint32_t param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100200;
  DAT_40100200 = uVar1 & 0xcf | param_2 << 4;
  return;
}

/* @k10d FUN_1044f07e @ 0x1044f07e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0202(uint32_t param_1,ushort param_2)

{
  DAT_40100202 = param_2 & 0xfff;
  return;
}

/* @k10d FUN_1044f08e @ 0x1044f08e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0206(uint32_t param_1,ushort param_2)

{
  DAT_40100206 = param_2 & 0xfff;
  return;
}

/* @k10d FUN_1044f09e @ 0x1044f09e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0208(uint32_t param_1,ushort param_2)

{
  DAT_40100208 = param_2 & 0xfff;
  return;
}

/* @k10d FUN_1044f0ae @ 0x1044f0ae
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0204(uint32_t param_1,ushort param_2)

{
  DAT_40100204 = param_2 & 0xfff;
  return;
}

/* @k10d FUN_1044f106 @ 0x1044f106
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_020a(uint32_t param_1,ushort param_2)

{
  DAT_4010020a = param_2 & 0x3ff;
  return;
}

/* @k10d FUN_1044f116 @ 0x1044f116
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_020e(uint32_t param_1,ushort param_2)

{
  DAT_4010020e = param_2 & 0x3ff;
  return;
}

/* @k10d FUN_1044f126 @ 0x1044f126
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0210(uint32_t param_1,ushort param_2)

{
  DAT_40100210 = param_2 & 0x3ff;
  return;
}

/* @k10d FUN_1044f136 @ 0x1044f136
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_020c(uint32_t param_1,ushort param_2)

{
  DAT_4010020c = param_2 & 0x3ff;
  return;
}

/* @k10d FUN_1044f18e @ 0x1044f18e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0212(uint32_t param_1,ushort param_2)

{
  DAT_40100212 = param_2 & 0x3ff;
  return;
}

/* @k10d FUN_1044f1b0 @ 0x1044f1b0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0214(uint32_t param_1,ushort param_2)

{
  DAT_40100214 = param_2 & 0xfff;
  return;
}

/* @k10d FUN_1044f1c0 @ 0x1044f1c0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0218(uint32_t param_1,ushort param_2)

{
  DAT_40100218 = param_2 & 0xfff;
  return;
}

/* @k10d FUN_1044f1d0 @ 0x1044f1d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_021a(uint32_t param_1,ushort param_2)

{
  DAT_4010021a = param_2 & 0xfff;
  return;
}

/* @k10d FUN_1044f1e0 @ 0x1044f1e0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0216(uint32_t param_1,ushort param_2)

{
  DAT_40100216 = param_2 & 0xfff;
  return;
}

/* @k10d FUN_1044f238 @ 0x1044f238
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 136 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0500(uint32_t param_1,ushort *param_2)

{
  DAT_40100500 = *param_2 & 0x1ff;
  DAT_40100502 = param_2[1] & 0x1ff;
  DAT_40100504 = param_2[2] & 0x1ff;
  DAT_40100506 = param_2[3] & 0x1ff;
  DAT_40100508 = param_2[4] & 0x1ff;
  DAT_4010050a = param_2[5] & 0x1ff;
  DAT_4010050c = param_2[6] & 0x1ff;
  DAT_4010050e = param_2[7] & 0x1ff;
  DAT_40100510 = param_2[8] & 0x1ff;
  return;
}

/* @k10d FUN_1044f32e @ 0x1044f32e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0520(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4,ushort param_5)

{
  DAT_40100520 = param_2 & 0xfff;
  DAT_40100522 = param_3 & 0xfff;
  DAT_40100524 = param_4 & 0xfff;
  DAT_40100526 = param_5 & 0xfff;
  return;
}

/* @k10d FUN_1044f35c @ 0x1044f35c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0528(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4,ushort param_5)

{
  DAT_40100528 = param_2 & 0xfff;
  DAT_4010052a = param_3 & 0xfff;
  DAT_4010052c = param_4 & 0xfff;
  DAT_4010052e = param_5 & 0xfff;
  return;
}

/* @k10d FUN_1044f38a @ 0x1044f38a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0530(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4,ushort param_5)

{
  DAT_40100530 = param_2 & 0xfff;
  DAT_40100532 = param_3 & 0xfff;
  DAT_40100534 = param_4 & 0xfff;
  DAT_40100536 = param_5 & 0xfff;
  return;
}

/* @k10d FUN_1044f3b8 @ 0x1044f3b8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0538(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4,ushort param_5)

{
  DAT_40100538 = param_2 & 0xfff;
  DAT_4010053a = param_3 & 0xfff;
  DAT_4010053c = param_4 & 0xfff;
  DAT_4010053e = param_5 & 0xfff;
  return;
}

/* @k10d FUN_1044f4be @ 0x1044f4be
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0540(uint32_t param_1,int param_2,int param_3,int param_4,uint param_5,int param_6)

{
  DAT_40100540 = param_2 << 0xc | param_3 << 8 | param_4 << 4 | param_5 | param_6 << 0x1c;
  return;
}

/* @k10d FUN_1044f4e0 @ 0x1044f4e0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0544(uint32_t param_1,int param_2,int param_3,int param_4,uint param_5,int param_6)

{
  DAT_40100544 = param_2 << 0xc | param_3 << 8 | param_4 << 4 | param_5 | param_6 << 0x1c;
  return;
}

/* @k10d FUN_1044f502 @ 0x1044f502
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0548(uint32_t param_1,int param_2,int param_3,int param_4,uint param_5,int param_6)

{
  DAT_40100548 = param_2 << 0xc | param_3 << 8 | param_4 << 4 | param_5 | param_6 << 0x1c;
  return;
}

/* @k10d FUN_1044f524 @ 0x1044f524
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_054c(uint32_t param_1,int param_2,int param_3,int param_4,uint param_5,int param_6)

{
  DAT_4010054c = param_2 << 0xc | param_3 << 8 | param_4 << 4 | param_5 | param_6 << 0x1c;
  return;
}

/* @k10d FUN_1044f626 @ 0x1044f626
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0560(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  DAT_40100560 = *param_2 & 0x3ffc;
  DAT_40100562 = param_2[1] & 0x3ffc;
  DAT_40100564 = param_2[2] & 0x3ffc;
  DAT_40100566 = param_2[3] & 0x3ffc;
  DAT_40100568 = param_2[4] & 0x3ffc;
  DAT_4010056a = param_2[5] & 0x3ffc;
  DAT_4010056c = param_2[6] & 0x3ffc;
  DAT_4010056e = param_2[7] & 0x3ffc;
  DAT_40100570 = param_2[8] & 0x3ffc;
  DAT_40100572 = *param_3 & 0xffc;
  DAT_40100574 = param_3[1] & 0xffc;
  DAT_40100576 = param_3[2] & 0xffc;
  DAT_40100578 = param_3[3] & 0xffc;
  DAT_4010057a = param_3[4] & 0xffc;
  DAT_4010057c = param_3[5] & 0xffc;
  return;
}

/* @k10d FUN_1044f700 @ 0x1044f700
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0580(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  DAT_40100580 = *param_2 & 0x3ffc;
  DAT_40100582 = param_2[1] & 0x3ffc;
  DAT_40100584 = param_2[2] & 0x3ffc;
  DAT_40100586 = param_2[3] & 0x3ffc;
  DAT_40100588 = param_2[4] & 0x3ffc;
  DAT_4010058a = param_2[5] & 0x3ffc;
  DAT_4010058c = param_2[6] & 0x3ffc;
  DAT_4010058e = param_2[7] & 0x3ffc;
  DAT_40100590 = param_2[8] & 0x3ffc;
  DAT_40100592 = *param_3 & 0xffc;
  DAT_40100594 = param_3[1] & 0xffc;
  DAT_40100596 = param_3[2] & 0xffc;
  DAT_40100598 = param_3[3] & 0xffc;
  DAT_4010059a = param_3[4] & 0xffc;
  DAT_4010059c = param_3[5] & 0xffc;
  return;
}

/* @k10d FUN_1044f7da @ 0x1044f7da
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_05a0(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  DAT_401005a0 = *param_2 & 0x3ffc;
  DAT_401005a2 = param_2[1] & 0x3ffc;
  DAT_401005a4 = param_2[2] & 0x3ffc;
  DAT_401005a6 = param_2[3] & 0x3ffc;
  DAT_401005a8 = param_2[4] & 0x3ffc;
  DAT_401005aa = param_2[5] & 0x3ffc;
  DAT_401005ac = param_2[6] & 0x3ffc;
  DAT_401005ae = param_2[7] & 0x3ffc;
  DAT_401005b0 = param_2[8] & 0x3ffc;
  DAT_401005b2 = *param_3 & 0xffc;
  DAT_401005b4 = param_3[1] & 0xffc;
  DAT_401005b6 = param_3[2] & 0xffc;
  DAT_401005b8 = param_3[3] & 0xffc;
  DAT_401005ba = param_3[4] & 0xffc;
  DAT_401005bc = param_3[5] & 0xffc;
  return;
}

/* @k10d FUN_1044f8b4 @ 0x1044f8b4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_05c0(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  DAT_401005c0 = *param_2 & 0x3ffc;
  DAT_401005c2 = param_2[1] & 0x3ffc;
  DAT_401005c4 = param_2[2] & 0x3ffc;
  DAT_401005c6 = param_2[3] & 0x3ffc;
  DAT_401005c8 = param_2[4] & 0x3ffc;
  DAT_401005ca = param_2[5] & 0x3ffc;
  DAT_401005cc = param_2[6] & 0x3ffc;
  DAT_401005ce = param_2[7] & 0x3ffc;
  DAT_401005d0 = param_2[8] & 0x3ffc;
  DAT_401005d2 = *param_3 & 0xffc;
  DAT_401005d4 = param_3[1] & 0xffc;
  DAT_401005d6 = param_3[2] & 0xffc;
  DAT_401005d8 = param_3[3] & 0xffc;
  DAT_401005da = param_3[4] & 0xffc;
  DAT_401005dc = param_3[5] & 0xffc;
  return;
}

/* @k10d FUN_1044f98e @ 0x1044f98e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_05e0(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  DAT_401005e0 = *param_2 & 0x3ffc;
  DAT_401005e2 = param_2[1] & 0x3ffc;
  DAT_401005e4 = param_2[2] & 0x3ffc;
  DAT_401005e6 = param_2[3] & 0x3ffc;
  DAT_401005e8 = param_2[4] & 0x3ffc;
  DAT_401005ea = param_2[5] & 0x3ffc;
  DAT_401005ec = param_2[6] & 0x3ffc;
  DAT_401005ee = param_2[7] & 0x3ffc;
  DAT_401005f0 = param_2[8] & 0x3ffc;
  DAT_401005f2 = *param_3 & 0xffc;
  DAT_401005f4 = param_3[1] & 0xffc;
  DAT_401005f6 = param_3[2] & 0xffc;
  DAT_401005f8 = param_3[3] & 0xffc;
  DAT_401005fa = param_3[4] & 0xffc;
  DAT_401005fc = param_3[5] & 0xffc;
  return;
}

/* @k10d FUN_1044fa68 @ 0x1044fa68
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0600(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  DAT_40100600 = *param_2 & 0x3ffc;
  DAT_40100602 = param_2[1] & 0x3ffc;
  DAT_40100604 = param_2[2] & 0x3ffc;
  DAT_40100606 = param_2[3] & 0x3ffc;
  DAT_40100608 = param_2[4] & 0x3ffc;
  DAT_4010060a = param_2[5] & 0x3ffc;
  DAT_4010060c = param_2[6] & 0x3ffc;
  DAT_4010060e = param_2[7] & 0x3ffc;
  DAT_40100610 = param_2[8] & 0x3ffc;
  DAT_40100612 = *param_3 & 0xffc;
  DAT_40100614 = param_3[1] & 0xffc;
  DAT_40100616 = param_3[2] & 0xffc;
  DAT_40100618 = param_3[3] & 0xffc;
  DAT_4010061a = param_3[4] & 0xffc;
  DAT_4010061c = param_3[5] & 0xffc;
  return;
}

/* @k10d FUN_1044fb42 @ 0x1044fb42
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0620(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  DAT_40100620 = *param_2 & 0x3ffc;
  DAT_40100622 = param_2[1] & 0x3ffc;
  DAT_40100624 = param_2[2] & 0x3ffc;
  DAT_40100626 = param_2[3] & 0x3ffc;
  DAT_40100628 = param_2[4] & 0x3ffc;
  DAT_4010062a = param_2[5] & 0x3ffc;
  DAT_4010062c = param_2[6] & 0x3ffc;
  DAT_4010062e = param_2[7] & 0x3ffc;
  DAT_40100630 = param_2[8] & 0x3ffc;
  DAT_40100632 = *param_3 & 0xffc;
  DAT_40100634 = param_3[1] & 0xffc;
  DAT_40100636 = param_3[2] & 0xffc;
  DAT_40100638 = param_3[3] & 0xffc;
  DAT_4010063a = param_3[4] & 0xffc;
  DAT_4010063c = param_3[5] & 0xffc;
  return;
}

/* @k10d FUN_1044fc1c @ 0x1044fc1c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0640(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  DAT_40100640 = *param_2 & 0x3ffc;
  DAT_40100642 = param_2[1] & 0x3ffc;
  DAT_40100644 = param_2[2] & 0x3ffc;
  DAT_40100646 = param_2[3] & 0x3ffc;
  DAT_40100648 = param_2[4] & 0x3ffc;
  DAT_4010064a = param_2[5] & 0x3ffc;
  DAT_4010064c = param_2[6] & 0x3ffc;
  DAT_4010064e = param_2[7] & 0x3ffc;
  DAT_40100650 = param_2[8] & 0x3ffc;
  DAT_40100652 = *param_3 & 0xffc;
  DAT_40100654 = param_3[1] & 0xffc;
  DAT_40100656 = param_3[2] & 0xffc;
  DAT_40100658 = param_3[3] & 0xffc;
  DAT_4010065a = param_3[4] & 0xffc;
  DAT_4010065c = param_3[5] & 0xffc;
  return;
}

/* @k10d FUN_1044fcf6 @ 0x1044fcf6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0660(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  DAT_40100660 = *param_2 & 0x3ffc;
  DAT_40100662 = param_2[1] & 0x3ffc;
  DAT_40100664 = param_2[2] & 0x3ffc;
  DAT_40100666 = param_2[3] & 0x3ffc;
  DAT_40100668 = param_2[4] & 0x3ffc;
  DAT_4010066a = param_2[5] & 0x3ffc;
  DAT_4010066c = param_2[6] & 0x3ffc;
  DAT_4010066e = param_2[7] & 0x3ffc;
  DAT_40100670 = param_2[8] & 0x3ffc;
  DAT_40100672 = *param_3 & 0xffc;
  DAT_40100674 = param_3[1] & 0xffc;
  DAT_40100676 = param_3[2] & 0xffc;
  DAT_40100678 = param_3[3] & 0xffc;
  DAT_4010067a = param_3[4] & 0xffc;
  DAT_4010067c = param_3[5] & 0xffc;
  return;
}

/* @k10d FUN_1044fdd0 @ 0x1044fdd0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0680(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  DAT_40100680 = *param_2 & 0x3ffc;
  DAT_40100682 = param_2[1] & 0x3ffc;
  DAT_40100684 = param_2[2] & 0x3ffc;
  DAT_40100686 = param_2[3] & 0x3ffc;
  DAT_40100688 = param_2[4] & 0x3ffc;
  DAT_4010068a = param_2[5] & 0x3ffc;
  DAT_4010068c = param_2[6] & 0x3ffc;
  DAT_4010068e = param_2[7] & 0x3ffc;
  DAT_40100690 = param_2[8] & 0x3ffc;
  DAT_40100692 = *param_3 & 0xffc;
  DAT_40100694 = param_3[1] & 0xffc;
  DAT_40100696 = param_3[2] & 0xffc;
  DAT_40100698 = param_3[3] & 0xffc;
  DAT_4010069a = param_3[4] & 0xffc;
  DAT_4010069c = param_3[5] & 0xffc;
  return;
}

/* @k10d FUN_1044feaa @ 0x1044feaa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_06a0(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  DAT_401006a0 = *param_2 & 0x3ffc;
  DAT_401006a2 = param_2[1] & 0x3ffc;
  DAT_401006a4 = param_2[2] & 0x3ffc;
  DAT_401006a6 = param_2[3] & 0x3ffc;
  DAT_401006a8 = param_2[4] & 0x3ffc;
  DAT_401006aa = param_2[5] & 0x3ffc;
  DAT_401006ac = param_2[6] & 0x3ffc;
  DAT_401006ae = param_2[7] & 0x3ffc;
  DAT_401006b0 = param_2[8] & 0x3ffc;
  DAT_401006b2 = *param_3 & 0xffc;
  DAT_401006b4 = param_3[1] & 0xffc;
  DAT_401006b6 = param_3[2] & 0xffc;
  DAT_401006b8 = param_3[3] & 0xffc;
  DAT_401006ba = param_3[4] & 0xffc;
  DAT_401006bc = param_3[5] & 0xffc;
  return;
}

/* @k10d FUN_1044ff84 @ 0x1044ff84
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_06c0(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  DAT_401006c0 = *param_2 & 0x3ffc;
  DAT_401006c2 = param_2[1] & 0x3ffc;
  DAT_401006c4 = param_2[2] & 0x3ffc;
  DAT_401006c6 = param_2[3] & 0x3ffc;
  DAT_401006c8 = param_2[4] & 0x3ffc;
  DAT_401006ca = param_2[5] & 0x3ffc;
  DAT_401006cc = param_2[6] & 0x3ffc;
  DAT_401006ce = param_2[7] & 0x3ffc;
  DAT_401006d0 = param_2[8] & 0x3ffc;
  DAT_401006d2 = *param_3 & 0xffc;
  DAT_401006d4 = param_3[1] & 0xffc;
  DAT_401006d6 = param_3[2] & 0xffc;
  DAT_401006d8 = param_3[3] & 0xffc;
  DAT_401006da = param_3[4] & 0xffc;
  DAT_401006dc = param_3[5] & 0xffc;
  return;
}

/* @k10d FUN_10450a66 @ 0x10450a66
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0c00(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100c00;
  uVar1 = uVar1 & 0x78ff;
  if (param_2 == 0) {
    uVar1 = uVar1 | 0x8000;
  }
  DAT_40100c00 = uVar1;
  return;
}

/* @k10d FUN_10450ab2 @ 0x10450ab2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0c04(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100c04;
  uVar1 = uVar1 & 0xf73;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x8000;
  }
  DAT_40100c04 = uVar1;
  return;
}

/* @k10d FUN_10450afe @ 0x10450afe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0c04_2(uint32_t param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100c04;
  DAT_40100c04 = uVar1 & 0x8073 | (param_2 & 0xf) << 8;
  return;
}

/* @k10d FUN_10450b3e @ 0x10450b3e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0c04_3(uint32_t param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100c04;
  DAT_40100c04 = uVar1 & 0x8f03 | param_2;
  return;
}

/* @k10d FUN_10450b72 @ 0x10450b72
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0c04_4(uint32_t param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100c04;
  DAT_40100c04 = uVar1 & 0x8f70 | param_2 & 3;
  return;
}

/* @k10d FUN_10450baa @ 0x10450baa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0c06(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100c06;
  uVar1 = uVar1 & 0x2773;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x8000;
  }
  DAT_40100c06 = uVar1;
  return;
}

/* @k10d FUN_10450bf6 @ 0x10450bf6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0c06_2(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100c06;
  uVar1 = uVar1 & 0x8773;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x2000;
  }
  DAT_40100c06 = uVar1;
  return;
}

/* @k10d FUN_10450c42 @ 0x10450c42
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0c06_3(uint32_t param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100c06;
  DAT_40100c06 = uVar1 & 0xa073 | (param_2 & 7) << 8;
  return;
}

/* @k10d FUN_10450c82 @ 0x10450c82
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0c06_4(uint32_t param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100c06;
  DAT_40100c06 = uVar1 & 0xa703 | param_2;
  return;
}

/* @k10d FUN_10450cb6 @ 0x10450cb6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0c06_5(uint32_t param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100c06;
  DAT_40100c06 = uVar1 & 0xa770 | param_2 & 3;
  return;
}

/* @k10d FUN_10450cee @ 0x10450cee
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
volatile void * prime_b2y_lut_set_reg_6000(uint32_t param_x0)

{
  return (volatile void *)&DAT_40106000;
}

/* @k10d FUN_10450cfe @ 0x10450cfe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0c00_2(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100c00;
  uVar1 = uVar1 & 0xb8ff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x4000;
  }
  DAT_40100c00 = uVar1;
  return;
}

/* @k10d FUN_10450d4a @ 0x10450d4a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0c00_3(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100c00;
  uVar1 = uVar1 & 0xd8ff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x2000;
  }
  DAT_40100c00 = uVar1;
  return;
}

/* @k10d FUN_10450d96 @ 0x10450d96
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0c00_4(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100c00;
  uVar1 = uVar1 & 0xe8ff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x1000;
  }
  DAT_40100c00 = uVar1;
  return;
}

/* @k10d FUN_10450de2 @ 0x10450de2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0c00_5(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_40100c00;
  uVar1 = uVar1 & 0xf0ff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x800;
  }
  DAT_40100c00 = uVar1;
  return;
}

/* @k10d FUN_10450e2e @ 0x10450e2e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 48 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0c00_6(uint32_t param_1,ushort param_2,ushort param_3)

{
  ushort uVar1;
  
  uVar1 = DAT_40100c00;
  DAT_40100c00 = uVar1 & 0xf800 | (param_2 & 0xf) << 4 | param_3 & 0xf;
  return;
}

/* @k10d FUN_10450e88 @ 0x10450e88
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 126_companion_spi_driver (address-natural: after write_low_byte_to_40100e00 0x1044ef22)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void prime_b2y_lut_set_reg_0c02(uint32_t param_1,short param_2,ushort param_3)

{
  DAT_40100c02 = param_2 << 8 | param_3 & 0xff;
  return;
}
