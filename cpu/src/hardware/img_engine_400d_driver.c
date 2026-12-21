/* Milestone Target #100 Phase B: ImgEngine400dDriver (cls_105a1e3c, 0x10 B, 50 typed methods).
 * 0x1044ceaa..0x1044d49c (Milbeaut M-4 0x400d0000..0x400d007b image-engine MMIO controller, service 0xc2)
 * consolidated from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"
#include "img_engine_400d_driver.h"

/* @k10d cls_105a1e3c_new @ 0x1044ceaa
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a1e3c; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a1e3c (vtable 0x105a1e3c, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105a1e3c; returns param_1
 * @end */

ImgEngine400dDriver *img_engine_400d_new(ImgEngine400dDriver *self)

{
  if ((self != (ImgEngine400dDriver *)0x0) || (self = (ImgEngine400dDriver *)heap_alloc((void *)sizeof(ImgEngine400dDriver)), self != (ImgEngine400dDriver *)0x0)) {
    irq_source_driver_base_new(&self->base);
    self->base.base.vtable = 0x105a1e3c/*ROM*/;
    self->base.irq_slot.vtable = 0x105a1e6c/*ROM*/;
  }
  return self;
}

/* @k10d cls_105a1e3c_delete @ 0x1044ceea
 * name: verified (structural evidence: stores vtable 0x105a1e3c to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a1e3c (vtable 0x105a1e3c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a1e3c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void img_engine_400d_delete(ImgEngine400dDriver *self, uint flags)

{
  if (self != (ImgEngine400dDriver *)0x0) {
    self->base.base.vtable = 0x105a1e3c/*ROM*/;
    self->base.irq_slot.vtable = 0x105a1e6c/*ROM*/;
    irq_source_driver_base_delete(&self->base, 0);
    if ((flags & 1U) != 0U) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d return_true_stub_1044cf2c @ 0x1044cf2c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a virtual method (slot 2) of class cls_105a1e3c. It contains no logic,
 *   memory access, or calls, simply returning 1. It likely serves as a default or no-op
 *   implementation for an interface method.
 * @end */

uint32_t img_engine_400d_init_noop(void)

{
  return 1;
}

/* @k10d return_one_stub_1044cf30 @ 0x1044cf30
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t img_engine_400d_start_noop(void)

{
  return 1;
}

/* @k10d empty_stub_1044cf34 @ 0x1044cf34
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_one_stub_1044cf30 0x1044cf30)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t img_engine_400d_shutdown_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_virtual_slot_two_on_offset_1044cf36 @ 0x1044cf36
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 2 on an object located at param_1 + 8.
 * summary:
 *   The function takes a single pointer argument, adds an offset of 8 bytes, and passes the
 *   result to irq_source_slot_dispatch. irq_source_slot_dispatch is a verified virtual method
 *   slot 2 of class cls_1059e408. This function acts as a thin wrapper or thunk to dispatch
 *   a virtual call on a sub-object or member at offset 8.
 * @end */

void img_engine_400d_dispatch_irq(ImgEngine400dDriver *self, uint32_t irq_arg)

{
  irq_source_slot_dispatch(&self->base.irq_slot, irq_arg);
  return;
}

/* @k10d set_ram400d0000_flag @ 0x1044cf46
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void img_engine_400d_set_enable(uint32_t param_1,int param_2)

{
  if (param_2 == 0) {
    uRam400d0000 = 0;
  }
  else {
    uRam400d0000 = 0x8000;
  }
  return;
}

/* @k10d check_ram400d0000_sign_bit @ 0x1044cf5c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns true if the sign bit of the global sRam400d0000 is set.
 * summary:
 *   The function reads the global variable sRam400d0000 and returns a boolean indicating
 *   whether its most significant bit is set (i.e., if interpreted as a signed integer, it
 *   is negative). It has no callees and performs no side effects. The specific role of
 *   sRam400d0000 is not determinable from the provided context.
 * @end */

bool img_engine_400d_is_enabled(uint32_t param_x0)

{
  return sRam400d0000 < 0;
}

/* @k10d FUN_1044cf6e @ 0x1044cf6e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 48 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_ctrl02_field_a(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_400d0002;
  uVar1 = uVar1 & 0x26c3;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x4000;
  }
  DAT_400d0002 = uVar1;
  return;
}

/* @k10d FUN_1044cfb4 @ 0x1044cfb4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 48 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_ctrl02_field_b(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_400d0002;
  uVar1 = uVar1 & 0x46c3;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x2000;
  }
  DAT_400d0002 = uVar1;
  return;
}

/* @k10d FUN_1044cffa @ 0x1044cffa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_ctrl02_mode(uint32_t param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_400d0002;
  DAT_400d0002 = uVar1 & 0x60c3 | param_2;
  return;
}

/* @k10d FUN_1044d02a @ 0x1044d02a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_ctrl02_field_c(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_400d0002;
  uVar1 = uVar1 & 0x6643;
  if (param_2 == 0) {
    uVar1 = uVar1 | 0x80;
  }
  DAT_400d0002 = uVar1;
  return;
}

/* @k10d FUN_1044d06a @ 0x1044d06a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_ctrl02_field_d(uint32_t param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = DAT_400d0002;
  uVar1 = uVar1 & 0x6683;
  if (param_2 == 0) {
    uVar1 = uVar1 | 0x40;
  }
  DAT_400d0002 = uVar1;
  return;
}

/* @k10d FUN_1044d0aa @ 0x1044d0aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_start_trigger(uint32_t param_x0)

{
  ushort uVar1;
  
  uVar1 = DAT_400d0002;
  DAT_400d0002 = uVar1 & 0xfffc | 1;
  return;
}

/* @k10d FUN_1044d0c2 @ 0x1044d0c2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_stop_trigger(uint32_t param_x0)

{
  ushort uVar1;
  
  uVar1 = DAT_400d0002;
  DAT_400d0002 = uVar1 & 0xfffc;
  return;
}

/* @k10d FUN_1044d0ec @ 0x1044d0ec
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0010(uint32_t param_1,ushort param_2)

{
  DAT_400d0010 = param_2 & 0x7e0;
  return;
}

/* @k10d FUN_1044d10a @ 0x1044d10a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0012(uint32_t param_1,ushort param_2)

{
  DAT_400d0012 = param_2 & 0xff0;
  return;
}

/* @k10d FUN_1044d128 @ 0x1044d128
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0014(uint32_t param_1,uint param_2)

{
  DAT_400d0014 = param_2 & 0x3ffffff0;
  return;
}

/* @k10d FUN_1044d14c @ 0x1044d14c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0018(uint32_t param_1,uint param_2)

{
  DAT_400d0018 = param_2 & 0x3ffffff0;
  return;
}

/* @k10d FUN_1044d170 @ 0x1044d170
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0020(uint32_t param_1,ushort param_2)

{
  DAT_400d0020 = param_2 & 0x1fe0;
  return;
}

/* @k10d FUN_1044d192 @ 0x1044d192
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0024(uint32_t param_1,uint param_2)

{
  DAT_400d0024 = param_2 & 0x3ffffff0;
  return;
}

/* @k10d FUN_1044d1b6 @ 0x1044d1b6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0028(uint32_t param_1,uint param_2)

{
  DAT_400d0028 = param_2 & 0x3ffffff0;
  return;
}

/* @k10d FUN_1044d1da @ 0x1044d1da
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_002c(uint32_t param_1,uint param_2)

{
  DAT_400d002c = param_2 & 0x3ffffff0;
  return;
}

/* @k10d FUN_1044d1fe @ 0x1044d1fe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0040(uint32_t param_1,ushort param_2)

{
  DAT_400d0040 = param_2 & 0x1ff;
  return;
}

/* @k10d FUN_1044d20e @ 0x1044d20e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0042(uint32_t param_1,ushort param_2)

{
  DAT_400d0042 = param_2 & 0x1ff;
  return;
}

/* @k10d FUN_1044d21e @ 0x1044d21e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0044(uint32_t param_1,ushort param_2)

{
  DAT_400d0044 = param_2 & 0x1ff;
  return;
}

/* @k10d FUN_1044d22e @ 0x1044d22e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0046(uint32_t param_1,ushort param_2)

{
  DAT_400d0046 = param_2 & 0x1ff;
  return;
}

/* @k10d FUN_1044d286 @ 0x1044d286
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0048(uint32_t param_1,ushort param_2)

{
  DAT_400d0048 = param_2 & 0x7ff;
  return;
}

/* @k10d FUN_1044d296 @ 0x1044d296
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_004a(uint32_t param_1,ushort param_2)

{
  DAT_400d004a = param_2 & 0x7ff;
  return;
}

/* @k10d FUN_1044d2a6 @ 0x1044d2a6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_004c(uint32_t param_1,ushort param_2)

{
  DAT_400d004c = param_2 & 0x7ff;
  return;
}

/* @k10d FUN_1044d2b6 @ 0x1044d2b6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_004e(uint32_t param_1,ushort param_2)

{
  DAT_400d004e = param_2 & 0x7ff;
  return;
}

/* @k10d FUN_1044d316 @ 0x1044d316
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0050(uint32_t param_1,uint16_t param_2)

{
  DAT_400d0050 = param_2;
  return;
}

/* @k10d FUN_1044d320 @ 0x1044d320
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0052(uint32_t param_1,uint16_t param_2)

{
  DAT_400d0052 = param_2;
  return;
}

/* @k10d FUN_1044d33e @ 0x1044d33e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0060(uint32_t param_1,uint16_t param_2)

{
  DAT_400d0060 = param_2;
  return;
}

/* @k10d FUN_1044d348 @ 0x1044d348
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0062(uint32_t param_1,uint16_t param_2)

{
  DAT_400d0062 = param_2;
  return;
}

/* @k10d FUN_1044d352 @ 0x1044d352
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0064(uint32_t param_1,uint16_t param_2)

{
  DAT_400d0064 = param_2;
  return;
}

/* @k10d FUN_1044d35c @ 0x1044d35c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0066(uint32_t param_1,uint16_t param_2)

{
  DAT_400d0066 = param_2;
  return;
}

/* @k10d FUN_1044d366 @ 0x1044d366
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0068(uint32_t param_1,uint16_t param_2)

{
  DAT_400d0068 = param_2;
  return;
}

/* @k10d FUN_1044d370 @ 0x1044d370
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_006a(uint32_t param_1,uint16_t param_2)

{
  DAT_400d006a = param_2;
  return;
}

/* @k10d FUN_1044d37a @ 0x1044d37a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_006c(uint32_t param_1,uint16_t param_2)

{
  DAT_400d006c = param_2;
  return;
}

/* @k10d FUN_1044d384 @ 0x1044d384
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_006e(uint32_t param_1,uint16_t param_2)

{
  DAT_400d006e = param_2;
  return;
}

/* @k10d FUN_1044d3de @ 0x1044d3de
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 68 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_regs_0070_0072(uint32_t param_1,ushort param_2,short param_3,short param_4,byte param_5)

{
  ushort uVar1;
  
  uVar1 = DAT_400d0070;
  DAT_400d0070 = uVar1 & 0xff00 | param_2 & 0xff;
  uVar1 = DAT_400d0070;
  DAT_400d0070 = uVar1 & 0xff | param_3 << 8;
  uVar1 = DAT_400d0072;
  DAT_400d0072 = uVar1 & 0xff | param_4 << 8;
  uVar1 = DAT_400d0072;
  DAT_400d0072 = uVar1 & 0xff00 | (ushort)param_5;
  return;
}

/* @k10d FUN_1044d456 @ 0x1044d456
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0074(uint32_t param_1,uint8_t param_2)

{
  DAT_400d0074 = param_2;
  return;
}

/* @k10d FUN_1044d460 @ 0x1044d460
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0078(uint32_t param_1,uint8_t param_2)

{
  DAT_400d0078 = param_2;
  return;
}

/* @k10d FUN_1044d46a @ 0x1044d46a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0075(uint32_t param_1,uint8_t param_2)

{
  DAT_400d0075 = param_2;
  return;
}

/* @k10d FUN_1044d474 @ 0x1044d474
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0079(uint32_t param_1,uint8_t param_2)

{
  DAT_400d0079 = param_2;
  return;
}

/* @k10d FUN_1044d47e @ 0x1044d47e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0076(uint32_t param_1,uint8_t param_2)

{
  DAT_400d0076 = param_2;
  return;
}

/* @k10d FUN_1044d488 @ 0x1044d488
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_007a(uint32_t param_1,uint8_t param_2)

{
  DAT_400d007a = param_2;
  return;
}

/* @k10d FUN_1044d492 @ 0x1044d492
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_0077(uint32_t param_1,uint8_t param_2)

{
  DAT_400d0077 = param_2;
  return;
}

/* @k10d FUN_1044d49c @ 0x1044d49c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 126_companion_spi_driver (address-natural: after check_ram400d0000_sign_bit 0x1044cf5c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void img_engine_400d_set_reg_007b(uint32_t param_1,uint8_t param_2)

{
  DAT_400d007b = param_2;
  return;
}
