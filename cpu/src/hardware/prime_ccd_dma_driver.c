/* Target #115 Phase B: PrimeCcdDmaDriver (cls_105a2728, 0x84 bytes, 284 methods).

 * Milbeaut PRIME CCD / SRO / Direct-DMA MMIO controller (0x40000000..0x4000efff).

 */

#include "frv_intrinsics.h"

#include "globals.h"

#include "funcs.h"

#include "prime_ccd_dma_driver.h"

#include "prime_fe_mmio_regs.h"

#include "irq_driver_base.h"

#include "irq_dispatcher.h"

/* @k10d cls_105a2728_new @ 0x10453b3a
 * name: verified (structural evidence: heap_alloc(0x84) when NULL; stores vtable 0x105a2728; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a2728 (vtable 0x105a2728, 0x84 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x84) when NULL; stores vtable 0x105a2728; returns param_1
 * @end */

PrimeCcdDmaDriver *prime_ccd_dma_new(PrimeCcdDmaDriver *self)
{
    if ((self != (PrimeCcdDmaDriver *)0x0) ||
        (self = (PrimeCcdDmaDriver *)heap_alloc((void *)sizeof(PrimeCcdDmaDriver)), self != (PrimeCcdDmaDriver *)0x0)) {
        irq_source_driver_base_new(&self->base);
        self->base.base.vtable = 0x105a2728/*ROM*/;
        self->base.irq_slot.vtable = 0x105a2758/*ROM*/;
        prime_ccd_ch_ctrl_new(&self->ch_ctrl[0], 0);
        prime_ccd_ch_ctrl_new(&self->ch_ctrl[1], 1);
        prime_ccd_ch_ctrl_new(&self->ch_ctrl[2], 2);
        prime_ccd_dma_base_init(&self->dma_ch[0], 0);
        prime_ccd_dma_base_init(&self->dma_ch[1], 1);
        prime_ccd_dma_base_init(&self->dma_ch[2], 2);
        prime_ccd_dma_base_init(&self->dma_ch[3], 3);
        prime_ccd_rd_ch_init(&self->rd_ch[0], 0);
        prime_ccd_rd_ch_init(&self->rd_ch[1], 1);
        prime_ccd_rd_ch_init(&self->rd_ch[2], 2);
    }
    return self;
}

/* @k10d cls_105a2728_delete @ 0x10453c06
 * name: verified (structural evidence: stores vtable 0x105a2728 to *this; heap_free(this) under (param_2 & 1))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a2728 (vtable 0x105a2728): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a2728 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void prime_ccd_dma_delete(PrimeCcdDmaDriver *self, uint flags)
{
    if (self != (PrimeCcdDmaDriver *)0x0) {
        self->base.base.vtable = 0x105a2728/*ROM*/;
        self->base.irq_slot.vtable = 0x105a2758/*ROM*/;
        prime_ccd_ch_ctrl_delete(&self->ch_ctrl[2], 2);
        prime_ccd_ch_ctrl_delete(&self->ch_ctrl[1], 2);
        prime_ccd_ch_ctrl_delete(&self->ch_ctrl[0], 2);
        irq_source_driver_base_delete(&self->base, 0);
        if ((flags & 1) != 0) {
            heap_free((void *)self);
        }
    }
    return;
}

/* @k10d return_constant_one_10453c72 @ 0x10453c72
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

uint32_t prime_ccd_dma_init_noop(void)
{
    return 1;
}

/* @k10d cls_105a2728_slot3_stub @ 0x10453c76
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Virtual method slot 3 of cls_105a2728 that unconditionally returns 1.
 * summary:
 *   The function body is a single `return 1;` with no arguments, no callees, and no side
 *   effects. It occupies virtual slot 3 of class cls_105a2728 (vtable 0x105a2728). The
 *   constant return value 1 likely signals a boolean true or a success/acknowledgement
 *   status, but the specific semantic role within the class cannot be determined from the
 *   code alone.
 * @end */

uint32_t prime_ccd_dma_start_noop(void)
{
    return 1;
}

/* @k10d empty_stub_10453c7a @ 0x10453c7a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after cls_105a2728_slot3_stub 0x10453c76)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_dma_stop_noop(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return self_raw;
}

/* @k10d call_virtual_slot_two_on_member_10453c7c @ 0x10453c7c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 2 of the object stored at offset 8 of the given object.
 * summary:
 *   Takes param_1 as an object pointer, loads the member pointer at offset 8, and calls its
 *   virtual method slot 2 (vtable offset 0x10) via irq_source_slot_dispatch. No other side
 *   effects are visible in this wrapper.
 * @end */

void prime_ccd_dma_dispatch_irq(PrimeCcdDmaDriver *self, uint32_t irq_arg)
{
    irq_source_slot_dispatch(&self->base.irq_slot, irq_arg);
    return;
}

/* @k10d FUN_10453cc2 @ 0x10453cc2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c010(uint32_t param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c010;
  uVar1 = uVar1 & 0x137;
  if (param_2 == 0) {
    uVar1 = uVar1 | 0x200;
  }
  DAT_4000c010 = uVar1;
  return;
}

/* @k10d FUN_10453d0e @ 0x10453d0e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c010_3d0e(uint32_t param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c010;
  uVar1 = uVar1 & 0x237;
  if (param_2 == 0) {
    uVar1 = uVar1 | 0x100;
  }
  DAT_4000c010 = uVar1;
  return;
}

/* @k10d FUN_10453d5a @ 0x10453d5a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 52 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c010_3d5a(uint32_t param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c010;
  uVar1 = uVar1 & 0x317;
  if (param_2 == 0) {
    uVar1 = uVar1 | 0x20;
  }
  DAT_4000c010 = uVar1;
  return;
}

/* @k10d FUN_10453da2 @ 0x10453da2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 52 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c010_3da2(uint32_t param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c010;
  uVar1 = uVar1 & 0x327;
  if (param_2 == 0) {
    uVar1 = uVar1 | 0x10;
  }
  DAT_4000c010 = uVar1;
  return;
}

/* @k10d FUN_10453dea @ 0x10453dea
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 52 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c010_3dea(uint32_t param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c010;
  uVar1 = uVar1 & 0x333;
  if (param_2 == 0) {
    uVar1 = uVar1 | 4;
  }
  DAT_4000c010 = uVar1;
  return;
}

/* @k10d FUN_10453e32 @ 0x10453e32
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 52 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c010_3e32(uint32_t param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c010;
  uVar1 = uVar1 & 0x335;
  if (param_2 == 0) {
    uVar1 = uVar1 | 2;
  }
  DAT_4000c010 = uVar1;
  return;
}

/* @k10d FUN_10453e7a @ 0x10453e7a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 52 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c010_3e7a(uint32_t param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c010;
  uVar1 = uVar1 & 0x336;
  if (param_2 == 0) {
    uVar1 = uVar1 | 1;
  }
  DAT_4000c010 = uVar1;
  return;
}

/* @k10d FUN_10453ec2 @ 0x10453ec2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c012(uint32_t param_1,short param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c012;
  DAT_4000c012 = uVar1 & 0x777 | param_2 << 0xc;
  return;
}

/* @k10d FUN_10453efc @ 0x10453efc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c012_3efc(uint32_t param_1,short param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c012;
  DAT_4000c012 = uVar1 & 0x7077 | param_2 << 8;
  return;
}

/* @k10d FUN_10453f36 @ 0x10453f36
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c012_3f36(uint32_t param_1,short param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c012;
  DAT_4000c012 = uVar1 & 0x7707 | param_2 << 4;
  return;
}

/* @k10d FUN_10453f6e @ 0x10453f6e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c012_3f6e(uint32_t param_1,ushort param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c012;
  DAT_4000c012 = uVar1 & 0x7770 | param_2;
  return;
}

/* @k10d FUN_10453fa2 @ 0x10453fa2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c014(uint32_t param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c014;
  uVar1 = uVar1 & 0x37ff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x4000;
  }
  DAT_4000c014 = uVar1;
  return;
}

/* @k10d FUN_10453fee @ 0x10453fee
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c014_3fee(uint32_t param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c014;
  uVar1 = uVar1 & 0x57ff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x2000;
  }
  DAT_4000c014 = uVar1;
  return;
}

/* @k10d FUN_1045403a @ 0x1045403a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c014_403a(uint32_t param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c014;
  uVar1 = uVar1 & 0x67ff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x1000;
  }
  DAT_4000c014 = uVar1;
  return;
}

/* @k10d FUN_10454086 @ 0x10454086
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c014_4086(uint32_t param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c014;
  uVar1 = uVar1 & 0x73ff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x400;
  }
  DAT_4000c014 = uVar1;
  return;
}

/* @k10d FUN_104540d2 @ 0x104540d2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c014_40d2(uint32_t param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c014;
  uVar1 = uVar1 & 0x75ff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x200;
  }
  DAT_4000c014 = uVar1;
  return;
}

/* @k10d FUN_1045411e @ 0x1045411e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c014_411e(uint32_t param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c014;
  uVar1 = uVar1 & 0x76ff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x100;
  }
  DAT_4000c014 = uVar1;
  return;
}

/* @k10d FUN_1045416a @ 0x1045416a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c014_416a(uint32_t param_1,short param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c014;
  DAT_4000c014 = uVar1 & 0x773f | param_2 << 6;
  return;
}

/* @k10d FUN_10454192 @ 0x10454192
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c014_4192(uint32_t param_1,short param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c014;
  DAT_4000c014 = uVar1 & 0x77cf | param_2 << 4;
  return;
}

/* @k10d FUN_104541ba @ 0x104541ba
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c014_41ba(uint32_t param_1,short param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c014;
  DAT_4000c014 = uVar1 & 0x77f3 | param_2 << 2;
  return;
}

/* @k10d FUN_104541e2 @ 0x104541e2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c014_41e2(uint32_t param_1,ushort param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c014;
  DAT_4000c014 = uVar1 & 0x77fc | param_2;
  return;
}

/* @k10d FUN_10454246 @ 0x10454246
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 66 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_104541e2 0x104541e2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_e000(uint32_t param_1,int param_2)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x3ff;
  iVar1 = 0;
  do {
    DAT_4000e000[(uint)iVar1 >> 1] = *(uint16_t *)(iVar1 + param_2);
    DAT_4000e000[((uint)iVar1 >> 1) + 1] = *(uint16_t *)(iVar1 + 2 + param_2);
    DAT_4000e000[((uint)iVar1 >> 1) + 2] = *(uint16_t *)(iVar1 + 4 + param_2);
    DAT_4000e000[((uint)iVar1 >> 1) + 3] = *(uint16_t *)(iVar1 + 6 + param_2);
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 8;
  } while (-1 < iVar2);
  return;
}

/* @k10d FUN_10454290 @ 0x10454290
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after call_virtual_slot_two_on_member_10453c7c 0x10453c7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c100(uint32_t param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c100;
  DAT_4000c100 = uVar1 & 0xfffe | (ushort)(param_2 != 0);
  return;
}

/* @k10d FUN_104542cc @ 0x104542cc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_10454290 0x10454290)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c102(uint32_t param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c102;
  DAT_4000c102 = uVar1 & 0xefff | (ushort)(param_2 == 0) << 0xc;
  return;
}

/* @k10d FUN_1045430c @ 0x1045430c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_10454290 0x10454290)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c102_430c(uint32_t param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c102;
  DAT_4000c102 = uVar1 & 0xffef | (ushort)(param_2 == 0) << 4;
  return;
}

/* @k10d FUN_1045434a @ 0x1045434a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_10454290 0x10454290)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c102_434a(uint32_t param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c102;
  DAT_4000c102 = uVar1 & 0xfffe | (ushort)(param_2 == 0);
  return;
}

/* @k10d FUN_10454386 @ 0x10454386
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_10454290 0x10454290)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c104(uint32_t param_1,ushort param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c104;
  DAT_4000c104 = uVar1 & 0xf000 | param_2 & 0xfff;
  return;
}

/* @k10d FUN_104543b6 @ 0x104543b6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_10454290 0x10454290)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c106(uint32_t param_1,ushort param_2)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c106;
  DAT_4000c106 = uVar1 & 0xf000 | param_2 & 0xfff;
  return;
}

/* @k10d FUN_104543e6 @ 0x104543e6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 86 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_10454290 0x10454290)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_dma_reg_c108(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4,ushort param_5)
{
  ushort uVar1;
  
  uVar1 = DAT_4000c108;
  DAT_4000c108 = uVar1 & 0xff3f | (param_2 & 3) << 6;
  uVar1 = DAT_4000c108;
  DAT_4000c108 = uVar1 & 0xffcf | (param_3 & 3) << 4;
  uVar1 = DAT_4000c108;
  DAT_4000c108 = uVar1 & 0xfff3 | (param_4 & 3) << 2;
  uVar1 = DAT_4000c108;
  DAT_4000c108 = uVar1 & 0xfffc | param_5 & 3;
  return;
}

/* @k10d construct_cls_105a2728_object @ 0x10454470
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Heap-allocates a 0x1c-byte object, initializes its six sub-fields via callees, and sets
 *   a type tag based on param_2.
 * summary:
 *   This function acts as a constructor for the class with vtable 0x105a2728. It allocates
 *   28 bytes (0x1c) from the heap if param_1 is NULL, then calls six unnamed initialization
 *   routines on the subsequent fields. Finally, it writes a 32-bit tag into the first field
 *   (0x40000000, 0x40004000, or 0x40008000) depending on the value of param_2 (0, 1, or 2).
 *   The caller cls_105a2728_new confirms this is the object construction routine for that
 *   specific class.
 * @end */

PrimeCcdChCtrl *prime_ccd_ch_ctrl_new(PrimeCcdChCtrl *self, int ch_idx)
{
    if ((self != (PrimeCcdChCtrl *)0x0) ||
        (self = (PrimeCcdChCtrl *)heap_alloc((void *)sizeof(PrimeCcdChCtrl)), self != (PrimeCcdChCtrl *)0x0)) {
        self->mmio_base = 0;
        prime_ccd_sub_wb_init(&self->sub_wb_base, ch_idx);
        prime_ccd_sub_lut_init(&self->sub_lut_base, ch_idx);
        prime_ccd_sub_flt_init(&self->sub_flt_base, ch_idx);
        prime_ccd_sub_stat_init(&self->sub_stat_base, ch_idx);
        prime_fe_clamp_base_init(&self->clamp_base, ch_idx);
        prime_fe_ob_base_init(&self->ob_base, ch_idx);
        if (ch_idx == 1) {
            self->mmio_base = 0x40004000;
        }
        else if (ch_idx == 2) {
            self->mmio_base = 0x40008000;
        }
        else {
            self->mmio_base = 0x40000000;
        }
    }
    return self;
}

/* @k10d free_heap_if_flag_set_10454526 @ 0x10454526
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_ch_ctrl_delete(PrimeCcdChCtrl *self, uint flags)
{
    if ((self != (PrimeCcdChCtrl *)0x0) && ((flags & 1) != 0)) {
        heap_free((void *)self);
    }
    return;
}

/* @k10d test_high_bit_of_first_word @ 0x10454562
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

bool prime_ccd_ch_op_4562(uint32_t *param_1)
{
  return (*(ushort *)*param_1 & 0x8000) != 0;
}

/* @k10d FUN_104545a8 @ 0x104545a8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after test_high_bit_of_first_word 0x10454562)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_op_45a8(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 2) = *(ushort *)(*param_1 + 2) & 0x3fff | param_2;
  return;
}

/* @k10d FUN_104545cc @ 0x104545cc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after test_high_bit_of_first_word 0x10454562)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_op_45cc(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 2) & 0xdfff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x2000;
  }
  *(ushort *)(*param_1 + 2) = uVar1;
  return;
}

/* @k10d FUN_1045460e @ 0x1045460e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after test_high_bit_of_first_word 0x10454562)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_op_460e(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 2) & 0xefff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x1000;
  }
  *(ushort *)(*param_1 + 2) = uVar1;
  return;
}

/* @k10d FUN_10454650 @ 0x10454650
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after test_high_bit_of_first_word 0x10454562)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_op_4650(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 2) & 0xf7ff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x800;
  }
  *(ushort *)(*param_1 + 2) = uVar1;
  return;
}

/* @k10d FUN_10454692 @ 0x10454692
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after test_high_bit_of_first_word 0x10454562)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_op_4692(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 2) = *(ushort *)(*param_1 + 2) & 63999 | param_2;
  return;
}

/* @k10d FUN_104546c0 @ 0x104546c0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 104 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after test_high_bit_of_first_word 0x10454562)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_op_46c0(int *param_1,int param_2,int param_3,int param_4,char param_5)
{
  ushort uStack_a;
  
  uStack_a = (ushort)(param_2 != 0);
  if (param_3 != 0) {
    uStack_a = uStack_a | 4;
  }
  if (param_4 != 0) {
    uStack_a = uStack_a | 0x1840;
  }
  if (param_5 != '\0') {
    uStack_a = uStack_a | 0x10;
  }
  *(ushort *)(*param_1 + 2) = *(ushort *)(*param_1 + 2) & 0xe700 | uStack_a;
  return;
}

/* @k10d FUN_10454728 @ 0x10454728
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after test_high_bit_of_first_word 0x10454562)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_op_4728(int *param_1)
{
  *(ushort *)(*param_1 + 2) = *(ushort *)(*param_1 + 2) & 0xe700;
  return;
}

/* @k10d FUN_10454796 @ 0x10454796
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after test_high_bit_of_first_word 0x10454562)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_op_4796(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 4) = *(ushort *)(*param_1 + 4) & 0x3fe0 | param_2;
  return;
}

/* @k10d FUN_104547c2 @ 0x104547c2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after test_high_bit_of_first_word 0x10454562)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_op_47c2(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 4) & 0xdfe0;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x2000;
  }
  *(ushort *)(*param_1 + 4) = uVar1;
  return;
}

/* @k10d FUN_10454802 @ 0x10454802
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after test_high_bit_of_first_word 0x10454562)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_op_4802(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 4) & 0xefe0;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x1000;
  }
  *(ushort *)(*param_1 + 4) = uVar1;
  return;
}

/* @k10d FUN_10454842 @ 0x10454842
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after test_high_bit_of_first_word 0x10454562)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_op_4842(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 4) & 0xf7e0;
  if (param_2 == 0) {
    uVar1 = uVar1 | 0x800;
  }
  *(ushort *)(*param_1 + 4) = uVar1;
  return;
}

/* @k10d FUN_10454880 @ 0x10454880
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after test_high_bit_of_first_word 0x10454562)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_op_4880(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 4) & 0xfbe0;
  if (param_2 == 0) {
    uVar1 = uVar1 | 0x400;
  }
  *(ushort *)(*param_1 + 4) = uVar1;
  return;
}

/* @k10d FUN_104548be @ 0x104548be
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after test_high_bit_of_first_word 0x10454562)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_op_48be(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 4) & 0xfde0;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x200;
  }
  *(ushort *)(*param_1 + 4) = uVar1;
  return;
}

/* @k10d set_flag_bit_8_in_object_field @ 0x104548fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_ch_op_48fe(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 4) & 0xfee0;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x100;
  }
  *(ushort *)(*param_1 + 4) = uVar1;
  return;
}

/* @k10d FUN_1045493e @ 0x1045493e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_flag_bit_8_in_object_field 0x104548fe)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_op_493e(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 4) = *(ushort *)(*param_1 + 4) & 0xff20 | param_2;
  return;
}

/* @k10d FUN_10454968 @ 0x10454968
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_flag_bit_8_in_object_field 0x104548fe)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_op_4968(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 4) & 0xffc0;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x20;
  }
  *(ushort *)(*param_1 + 4) = uVar1;
  return;
}

/* @k10d FUN_104549be @ 0x104549be
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_flag_bit_8_in_object_field 0x104548fe)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_c_49be(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 0xc) & 0xf;
  if (param_2 == 1) {
    uVar1 = uVar1 | 0x80;
  }
  *(ushort *)(*param_1 + 0xc) = uVar1;
  return;
}

/* @k10d set_flag_bit3_in_object_field @ 0x104549f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_ch_reg_c_49f2(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 0xc) & 0x87;
  if (param_2 != 0) {
    uVar1 = uVar1 | 8;
  }
  *(ushort *)(*param_1 + 0xc) = uVar1;
  return;
}

/* @k10d set_object_flag_bit2_10454a2c @ 0x10454a2c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_ch_reg_c_4a2c(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 0xc) & 0x8b;
  if (param_2 != 0) {
    uVar1 = uVar1 | 4;
  }
  *(ushort *)(*param_1 + 0xc) = uVar1;
  return;
}

/* @k10d set_object_flag_bit1 @ 0x10454a66
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_ch_reg_c_4a66(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 0xc) & 0x8d;
  if (param_2 != 0) {
    uVar1 = uVar1 | 2;
  }
  *(ushort *)(*param_1 + 0xc) = uVar1;
  return;
}

/* @k10d set_object_flag_bit0 @ 0x10454aa0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_ch_reg_c_4aa0(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 0xc) & 0x8e;
  if (param_2 != 0) {
    uVar1 = uVar1 | 1;
  }
  *(ushort *)(*param_1 + 0xc) = uVar1;
  return;
}

/* @k10d FUN_10454ada @ 0x10454ada
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bit0 0x10454aa0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_e_4ada(int *param_1,ushort param_2,ushort param_3)
{
  *(ushort *)(*param_1 + 0xe) = *(ushort *)(*param_1 + 0xe) & 0x3d3d & (param_2 ^ 0xffff) | param_3;
  return;
}

/* @k10d FUN_10454b0a @ 0x10454b0a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bit0 0x10454aa0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_d2_4b0a(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0xd2) = (param_2 ^ 0xffff) + 1 & 0x1ff;
  return;
}

/* @k10d FUN_10454b20 @ 0x10454b20
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bit0 0x10454aa0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_104_4b20(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x104) = (param_2 ^ 0xffff) + 1 & 0x1ff;
  return;
}

/* @k10d FUN_10454b38 @ 0x10454b38
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bit0 0x10454aa0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_106_4b38(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x106) = (param_2 ^ 0xffff) + 1 & 0x1ff;
  return;
}

/* @k10d FUN_10454b50 @ 0x10454b50
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bit0 0x10454aa0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_108_4b50(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x108) = (param_2 ^ 0xffff) + 1 & 0x1ff;
  return;
}

/* @k10d FUN_10454bae @ 0x10454bae
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bit0 0x10454aa0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_op_4bae(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 200) = (param_2 ^ 0xffff) + 1 & 0x1ff;
  return;
}

/* @k10d FUN_10454bc4 @ 0x10454bc4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bit0 0x10454aa0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_ca_4bc4(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0xca) = (param_2 ^ 0xffff) + 1 & 0x1ff;
  return;
}

/* @k10d FUN_10454bda @ 0x10454bda
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bit0 0x10454aa0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_cc_4bda(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0xcc) = (param_2 ^ 0xffff) + 1 & 0x1ff;
  return;
}

/* @k10d FUN_10454bf0 @ 0x10454bf0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bit0 0x10454aa0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_ce_4bf0(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0xce) = (param_2 ^ 0xffff) + 1 & 0x1ff;
  return;
}

/* @k10d FUN_10454c46 @ 0x10454c46
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bit0 0x10454aa0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_d4_4c46(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0xd4) = param_2 & 0x7ff;
  return;
}

/* @k10d FUN_10454c54 @ 0x10454c54
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bit0 0x10454aa0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_d6_4c54(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0xd6) = param_2 & 0x7ff;
  return;
}

/* @k10d FUN_10454c62 @ 0x10454c62
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bit0 0x10454aa0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_d8_4c62(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0xd8) = param_2 & 0x7ff;
  return;
}

/* @k10d FUN_10454c70 @ 0x10454c70
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bit0 0x10454aa0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_da_4c70(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0xda) = param_2 & 0x7ff;
  return;
}

/* @k10d set_object_flag_bits_0x110 @ 0x10454cc8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_ch_reg_110_4cc8(int *param_1,int param_2,int param_3)
{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = *(ushort *)(*param_1 + 0x110) & 0x3eff;
  uVar2 = uVar1;
  if (param_3 == 0) {
    uVar2 = uVar1 | 0x8000;
  }
  if (param_2 != 0) {
    uVar2 = uVar1 | 0x4000;
  }
  *(ushort *)(*param_1 + 0x110) = uVar2;
  return;
}

/* @k10d FUN_10454d22 @ 0x10454d22
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bits_0x110 0x10454cc8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_110_4d22(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 0x110) & 0xdeff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x2000;
  }
  *(ushort *)(*param_1 + 0x110) = uVar1;
  return;
}

/* @k10d FUN_10454d66 @ 0x10454d66
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bits_0x110 0x10454cc8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_110_4d66(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 0x110) & 0xeeff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x1000;
  }
  *(ushort *)(*param_1 + 0x110) = uVar1;
  return;
}

/* @k10d FUN_10454daa @ 0x10454daa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bits_0x110 0x10454cc8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_110_4daa(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 0x110) & 0xf6ff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x800;
  }
  *(ushort *)(*param_1 + 0x110) = uVar1;
  return;
}

/* @k10d FUN_10454dee @ 0x10454dee
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bits_0x110 0x10454cc8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_110_4dee(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 0x110) & 0xfaff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x400;
  }
  *(ushort *)(*param_1 + 0x110) = uVar1;
  return;
}

/* @k10d FUN_10454e32 @ 0x10454e32
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bits_0x110 0x10454cc8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_110_4e32(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 0x110) & 0xfcff;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x200;
  }
  *(ushort *)(*param_1 + 0x110) = uVar1;
  return;
}

/* @k10d FUN_10454e76 @ 0x10454e76
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bits_0x110 0x10454cc8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_110_4e76(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x110) = *(ushort *)(*param_1 + 0x110) & 0xfe00 | param_2;
  return;
}

/* @k10d FUN_10454ea2 @ 0x10454ea2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bits_0x110 0x10454cc8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_112_4ea2(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x112) = param_2 & 0x1fff;
  return;
}

/* @k10d FUN_10454ec4 @ 0x10454ec4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bits_0x110 0x10454cc8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_114_4ec4(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x114) = param_2 & 0x1ff;
  return;
}

/* @k10d FUN_10454ee6 @ 0x10454ee6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bits_0x110 0x10454cc8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_116_4ee6(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x116) = param_2 & 0x3fff;
  return;
}

/* @k10d FUN_10454f08 @ 0x10454f08
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bits_0x110 0x10454cc8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_118_4f08(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x118) = param_2 & 0x1ff;
  return;
}

/* @k10d FUN_10454f2a @ 0x10454f2a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bits_0x110 0x10454cc8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_11a_4f2a(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x11a) = param_2 & 0x3fff;
  return;
}

/* @k10d FUN_10454f4c @ 0x10454f4c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after set_object_flag_bits_0x110 0x10454cc8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_11c_4f4c(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x11c) = param_2 & 0x1ff;
  return;
}

/* @k10d update_14bit_saturation_field @ 0x10455034
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Updates a 14-bit saturation value within a 16-bit field at offset 0x318a of a
 *   structure.
 * summary:
 *   The function takes a pointer to a pointer (param_1) and a 16-bit value (param_2). It
 *   reads the 16-bit word at offset 0x318a from the structure pointed to by *param_1, masks
 *   out the lower 14 bits, and ORs in the lower 14 bits of param_2. This preserves the
 *   upper 2 bits of the original word while replacing the lower 14 bits with the new
 *   saturation value. No callees are invoked.
 * @end */

void prime_ccd_ch_reg_318a_5034(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x318a) = *(ushort *)(*param_1 + 0x318a) & 0xc000 | param_2 & 0x3fff;
  return;
}

/* @k10d alloc_channel_base_pointer @ 0x1045506e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Allocates a 4-byte object and initializes it with a base address selected by a channel
 *   index.
 * summary:
 *   The function allocates 4 bytes from the heap if param_1 is null, otherwise uses the
 *   provided pointer. It writes a base address into the allocated memory based on param_2:
 *   0x40000000 for index 0 or default, 0x40004000 for index 1, and 0x40008000 for index 2.
 *   These addresses likely correspond to different hardware channels or memory-mapped
 *   regions within the 0x40000000 block.
 * @end */

void prime_ccd_sub_wb_init(uint32_t *param_1, int param_2)
{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)4), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    if (param_2 == 1) {
      *param_1 = 0x40004000;
    }
    else if (param_2 == 2) {
      *param_1 = 0x40008000;
    }
    else {
      *param_1 = 0x40000000;
    }
  }
  return;
}

/* @k10d FUN_104550ca @ 0x104550ca
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_12_50ca(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x12) = param_2 & 0xfff;
  return;
}

/* @k10d FUN_104550e8 @ 0x104550e8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_10_50e8(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x10) = param_2 & 0xfff;
  return;
}

/* @k10d FUN_10455106 @ 0x10455106
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_16_5106(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x16) = param_2 & 0xfe;
  return;
}

/* @k10d FUN_10455120 @ 0x10455120
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_14_5120(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x14) = param_2 & 0x7e;
  return;
}

/* @k10d FUN_1045513a @ 0x1045513a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_18_513a(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x18) = *(ushort *)(*param_1 + 0x18) & 0x3e00 | param_2;
  return;
}

/* @k10d FUN_10455164 @ 0x10455164
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_18_5164(int *param_1,short param_2)
{
  *(ushort *)(*param_1 + 0x18) = *(ushort *)(*param_1 + 0x18) & 0x3e | param_2 << 8;
  return;
}

/* @k10d FUN_10455192 @ 0x10455192
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 52 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_1a_5192(int *param_1,uint param_2,uint param_3,uint param_4,ushort param_5)
{
  *(ushort *)(*param_1 + 0x1a) = (ushort)(param_2 >> 1) & 0x1ff;
  *(ushort *)(*param_1 + 0x1c) = (ushort)(param_3 >> 1) & 0x1ff;
  *(ushort *)(*param_1 + 0x1e) = (ushort)(param_4 >> 1) & 0x1ff;
  *(ushort *)(*param_1 + 10) = param_5 >> 1 & 0x1ff;
  return;
}

/* @k10d FUN_10455200 @ 0x10455200
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_1e0_5200(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x1e0) = *(ushort *)(*param_1 + 0x1e0) & 0x7e00 | param_2;
  return;
}

/* @k10d FUN_1045522e @ 0x1045522e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_1e0_522e(int *param_1,short param_2)
{
  *(ushort *)(*param_1 + 0x1e0) = *(ushort *)(*param_1 + 0x1e0) & 0xfe | param_2 << 8;
  return;
}

/* @k10d FUN_10455260 @ 0x10455260
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_1e2_5260(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x1e2) = *(ushort *)(*param_1 + 0x1e2) & 0x7e00 | param_2;
  return;
}

/* @k10d FUN_1045528e @ 0x1045528e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_1e2_528e(int *param_1,short param_2)
{
  *(ushort *)(*param_1 + 0x1e2) = *(ushort *)(*param_1 + 0x1e2) & 0xfe | param_2 << 8;
  return;
}

/* @k10d FUN_104554c6 @ 0x104554c6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_38_54c6(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x38) = param_2 & 0xffe;
  return;
}

/* @k10d FUN_104554d4 @ 0x104554d4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_3a_54d4(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x3a) = param_2 & 0xffe;
  return;
}

/* @k10d FUN_104554e2 @ 0x104554e2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_3c_54e2(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x3c) = param_2 & 0xffe;
  return;
}

/* @k10d FUN_104554f0 @ 0x104554f0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_channel_base_pointer 0x1045506e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_3e_54f0(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x3e) = param_2 & 0xffe;
  return;
}

/* @k10d alloc_and_init_heap_word @ 0x1045557e
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Allocates a 4-byte heap word (or reuses a provided pointer) and stores a
 *   0x40000000-based value selected by param_2.
 * summary:
 *   If param_1 is NULL it calls heap_alloc(4); on success it writes 0x40000000, 0x40004000,
 *   or 0x40008000 into the first word depending on param_2 (0,1,2), defaulting to
 *   0x40000000 otherwise. The function is in the rtos_wrappers_and_heap module and only
 *   uses heap_alloc. The meaning of the stored 0x4000xxxx values is not determinable from
 *   the pseudocode alone.
 * @end */

void prime_ccd_sub_lut_init(uint32_t *param_1, int param_2)
{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)4), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    if (param_2 == 1) {
      *param_1 = 0x40004000;
    }
    else if (param_2 == 2) {
      *param_1 = 0x40008000;
    }
    else {
      *param_1 = 0x40000000;
    }
  }
  return;
}

/* @k10d write_masked_word_to_object_offset_104555da @ 0x104555da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_ch_reg_3000_55da(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x3000) = param_2 & 0xfff;
  return;
}

/* @k10d write_masked_word_to_object_offset_104555ea @ 0x104555ea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_ch_reg_3008_55ea(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x3008) = param_2 & 0xfff;
  return;
}

/* @k10d write_masked_word_to_object_offset_1045561e @ 0x1045561e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_ch_reg_3002_561e(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x3002) = param_2 & 0x1fff;
  return;
}

/* @k10d write_masked_word_to_object_offset_1045562e @ 0x1045562e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_ch_reg_300a_562e(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x300a) = param_2 & 0x1fff;
  return;
}

/* @k10d write_masked_word_to_object_offset_10455662 @ 0x10455662
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_ch_reg_3004_5662(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x3004) = param_2 & 0xffe;
  return;
}

/* @k10d write_masked_word_to_object_offset_10455672 @ 0x10455672
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_ch_reg_300c_5672(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x300c) = param_2 & 0xffe;
  return;
}

/* @k10d write_masked_word_to_object_offset_104556a6 @ 0x104556a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_ch_reg_3006_56a6(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x3006) = param_2 & 0x1ffe;
  return;
}

/* @k10d write_masked_word_to_object_offset_104556b6 @ 0x104556b6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_ch_reg_300e_56b6(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x300e) = param_2 & 0xfe;
  return;
}

/* @k10d write_two_bytes_to_object_offset_104556e6 @ 0x104556e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_ch_reg_3010_56e6(int *param_1,uint16_t param_2)
{
  *(uint16_t *)(*param_1 + 0x3010) = param_2;
  return;
}

/* @k10d write_two_bytes_to_object_offset_104556fe @ 0x104556fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_ch_reg_3012_56fe(int *param_1,uint16_t param_2)
{
  *(uint16_t *)(*param_1 + 0x3012) = param_2;
  return;
}

/* @k10d write_masked_value_to_object_offset_10455716 @ 0x10455716
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_ch_reg_3014_5716(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x3014) = param_2 & 0x3fff;
  return;
}

/* @k10d write_masked_word_to_object_offset_10455726 @ 0x10455726
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_ch_reg_3016_5726(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x3016) = param_2 & 0x3fff;
  return;
}

/* @k10d FUN_1045575a @ 0x1045575a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after write_masked_word_to_object_offset_10455726 0x10455726)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_3018_575a(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x3018);
}

/* @k10d FUN_10455764 @ 0x10455764
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after write_masked_word_to_object_offset_10455726 0x10455726)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_301c_5764(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x301c);
}

/* @k10d FUN_1045576e @ 0x1045576e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after write_masked_word_to_object_offset_10455726 0x10455726)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_3020_576e(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x3020);
}

/* @k10d FUN_10455778 @ 0x10455778
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after write_masked_word_to_object_offset_10455726 0x10455726)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_3024_5778(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x3024);
}

/* @k10d FUN_10455782 @ 0x10455782
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after write_masked_word_to_object_offset_10455726 0x10455726)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_3028_5782(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x3028);
}

/* @k10d FUN_1045578c @ 0x1045578c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after write_masked_word_to_object_offset_10455726 0x10455726)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_302c_578c(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x302c);
}

/* @k10d FUN_10455796 @ 0x10455796
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after write_masked_word_to_object_offset_10455726 0x10455726)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_3030_5796(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x3030);
}

/* @k10d FUN_104557a0 @ 0x104557a0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after write_masked_word_to_object_offset_10455726 0x10455726)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_3034_57a0(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x3034);
}

/* @k10d FUN_104557aa @ 0x104557aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after write_masked_word_to_object_offset_10455726 0x10455726)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint16_t prime_ccd_ch_reg_3038_57aa(int *param_1)
{
  return *(uint16_t *)(*param_1 + 0x3038);
}

/* @k10d FUN_104557b4 @ 0x104557b4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after write_masked_word_to_object_offset_10455726 0x10455726)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint16_t prime_ccd_ch_reg_303a_57b4(int *param_1)
{
  return *(uint16_t *)(*param_1 + 0x303a);
}

/* @k10d FUN_104557be @ 0x104557be
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after write_masked_word_to_object_offset_10455726 0x10455726)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint16_t prime_ccd_ch_reg_303c_57be(int *param_1)
{
  return *(uint16_t *)(*param_1 + 0x303c);
}

/* @k10d FUN_104557c8 @ 0x104557c8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after write_masked_word_to_object_offset_10455726 0x10455726)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint16_t prime_ccd_ch_reg_303e_57c8(int *param_1)
{
  return *(uint16_t *)(*param_1 + 0x303e);
}

/* @k10d alloc_and_init_pointer_word @ 0x104557d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_sub_flt_init(uint32_t *param_1, int param_2)
{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)4), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    if (param_2 == 1) {
      *param_1 = 0x40004000;
    }
    else if (param_2 == 2) {
      *param_1 = 0x40008000;
    }
    else {
      *param_1 = 0x40000000;
    }
  }
  return;
}

/* @k10d FUN_1045582e @ 0x1045582e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_60_582e(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x60) = param_2 & 0xffe;
  return;
}

/* @k10d FUN_1045583c @ 0x1045583c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_62_583c(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x62) = param_2 & 0xffe;
  return;
}

/* @k10d FUN_1045584a @ 0x1045584a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_op_584a(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 100) = param_2 & 0xffe;
  return;
}

/* @k10d FUN_10455858 @ 0x10455858
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_66_5858(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x66) = param_2 & 0xffe;
  return;
}

/* @k10d FUN_10455866 @ 0x10455866
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_68_5866(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x68) = param_2 & 0xffe;
  return;
}

/* @k10d FUN_10455874 @ 0x10455874
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_120_5874(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x120) = param_2 & 0xffe;
  return;
}

/* @k10d FUN_10455884 @ 0x10455884
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_122_5884(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x122) = param_2 & 0xffe;
  return;
}

/* @k10d FUN_10455894 @ 0x10455894
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_124_5894(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x124) = param_2 & 0xffe;
  return;
}

/* @k10d FUN_104558a4 @ 0x104558a4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_126_58a4(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x126) = param_2 & 0xffe;
  return;
}

/* @k10d FUN_104558b4 @ 0x104558b4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_128_58b4(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x128) = param_2 & 0xffe;
  return;
}

/* @k10d FUN_104558c4 @ 0x104558c4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_5a_58c4(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x5a) = param_2 & 0xffe;
  return;
}

/* @k10d FUN_1045598c @ 0x1045598c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_6a_598c(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x6a) = param_2 & 0x1ffe;
  return;
}

/* @k10d FUN_1045599a @ 0x1045599a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_6c_599a(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x6c) = param_2 & 0x1ffe;
  return;
}

/* @k10d FUN_104559a8 @ 0x104559a8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_6e_59a8(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x6e) = param_2 & 0x1ffe;
  return;
}

/* @k10d FUN_104559b6 @ 0x104559b6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_70_59b6(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x70) = param_2 & 0x1ffe;
  return;
}

/* @k10d FUN_104559c4 @ 0x104559c4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_72_59c4(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x72) = param_2 & 0x1ffe;
  return;
}

/* @k10d FUN_104559d2 @ 0x104559d2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_12a_59d2(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x12a) = param_2 & 0x1ffe;
  return;
}

/* @k10d FUN_104559e2 @ 0x104559e2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_op_59e2(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 300) = param_2 & 0x1ffe;
  return;
}

/* @k10d FUN_104559f2 @ 0x104559f2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_12e_59f2(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x12e) = param_2 & 0x1ffe;
  return;
}

/* @k10d FUN_10455a02 @ 0x10455a02
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_130_5a02(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x130) = param_2 & 0x1ffe;
  return;
}

/* @k10d FUN_10455a12 @ 0x10455a12
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_132_5a12(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x132) = param_2 & 0x1ffe;
  return;
}

/* @k10d FUN_10455a22 @ 0x10455a22
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_5c_5a22(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x5c) = param_2 & 0x1ffe;
  return;
}

/* @k10d FUN_10455aea @ 0x10455aea
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_74_5aea(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x74) = (param_2 & 0xfe) << 8;
  return;
}

/* @k10d FUN_10455b04 @ 0x10455b04
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_86_5b04(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x86) = param_2 & 0x3fe;
  return;
}

/* @k10d FUN_10455b1e @ 0x10455b1e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_134_5b1e(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x134) = (param_2 & 0xfe) << 8;
  return;
}

/* @k10d FUN_10455b3c @ 0x10455b3c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_146_5b3c(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x146) = param_2 & 0x3fe;
  return;
}

/* @k10d FUN_10455b5a @ 0x10455b5a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_5e_5b5a(int *param_1,short param_2)
{
  *(ushort *)(*param_1 + 0x5e) = *(ushort *)(*param_1 + 0x5e) & 0xfe | param_2 << 8;
  return;
}

/* @k10d FUN_10455b80 @ 0x10455b80
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_5e_5b80(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x5e) = *(ushort *)(*param_1 + 0x5e) & 0xfe00 | param_2;
  return;
}

/* @k10d FUN_10455ba6 @ 0x10455ba6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_76_5ba6(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x76) = param_2 & 0x3f;
  return;
}

/* @k10d FUN_10455bc0 @ 0x10455bc0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_136_5bc0(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x136) = param_2 & 0x3f;
  return;
}

/* @k10d FUN_10455bde @ 0x10455bde
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_78_5bde(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x78) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455bf4 @ 0x10455bf4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_138_5bf4(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x138) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455c0e @ 0x10455c0e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_7a_5c0e(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x7a) = param_2 & 0x7f;
  return;
}

/* @k10d FUN_10455c28 @ 0x10455c28
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_13a_5c28(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x13a) = param_2 & 0x7f;
  return;
}

/* @k10d FUN_10455c46 @ 0x10455c46
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_7c_5c46(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x7c) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455c5c @ 0x10455c5c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_13c_5c5c(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x13c) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455c76 @ 0x10455c76
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_7e_5c76(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x7e) = param_2 & 0x7f;
  return;
}

/* @k10d FUN_10455c90 @ 0x10455c90
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_13e_5c90(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x13e) = param_2 & 0x7f;
  return;
}

/* @k10d FUN_10455cae @ 0x10455cae
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_80_5cae(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x80) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455cc4 @ 0x10455cc4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_140_5cc4(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x140) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455cde @ 0x10455cde
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_82_5cde(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x82) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455cf4 @ 0x10455cf4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_142_5cf4(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x142) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455d0e @ 0x10455d0e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_84_5d0e(int *param_1,short param_2)
{
  *(ushort *)(*param_1 + 0x84) = *(ushort *)(*param_1 + 0x84) & 0xff | param_2 << 8;
  return;
}

/* @k10d FUN_10455d2a @ 0x10455d2a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_84_5d2a(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x84) = *(ushort *)(*param_1 + 0x84) & 0xff00 | param_2 & 0xff;
  return;
}

/* @k10d FUN_10455d4a @ 0x10455d4a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_144_5d4a(int *param_1,short param_2)
{
  *(ushort *)(*param_1 + 0x144) = *(ushort *)(*param_1 + 0x144) & 0xff | param_2 << 8;
  return;
}

/* @k10d FUN_10455d6a @ 0x10455d6a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_144_5d6a(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x144) = *(ushort *)(*param_1 + 0x144) & 0xff00 | param_2 & 0xff;
  return;
}

/* @k10d FUN_10455d8e @ 0x10455d8e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_op_5d8e(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 400) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455d9a @ 0x10455d9a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_192_5d9a(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x192) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455da6 @ 0x10455da6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_194_5da6(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x194) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455db2 @ 0x10455db2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_196_5db2(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x196) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455dbe @ 0x10455dbe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_198_5dbe(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x198) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455dca @ 0x10455dca
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_19e_5dca(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x19e) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455dd6 @ 0x10455dd6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_1a0_5dd6(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x1a0) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455de2 @ 0x10455de2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_1a2_5de2(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x1a2) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455dee @ 0x10455dee
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_1a4_5dee(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x1a4) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455dfa @ 0x10455dfa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_1a6_5dfa(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x1a6) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455e92 @ 0x10455e92
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_19a_5e92(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x19a) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455eac @ 0x10455eac
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_1a8_5eac(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x1a8) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455ec6 @ 0x10455ec6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_19c_5ec6(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x19c) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455ee0 @ 0x10455ee0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_1aa_5ee0(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x1aa) = param_2 & 0xff;
  return;
}

/* @k10d FUN_10455efa @ 0x10455efa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_88_5efa(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x88);
}

/* @k10d FUN_10455f02 @ 0x10455f02
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_8c_5f02(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x8c);
}

/* @k10d FUN_10455f0a @ 0x10455f0a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_90_5f0a(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x90);
}

/* @k10d FUN_10455f12 @ 0x10455f12
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_94_5f12(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x94);
}

/* @k10d FUN_10455f1a @ 0x10455f1a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_98_5f1a(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x98);
}

/* @k10d FUN_10455f22 @ 0x10455f22
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_148_5f22(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x148);
}

/* @k10d FUN_10455f2c @ 0x10455f2c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_14c_5f2c(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x14c);
}

/* @k10d FUN_10455f36 @ 0x10455f36
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_150_5f36(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x150);
}

/* @k10d FUN_10455f40 @ 0x10455f40
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_154_5f40(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x154);
}

/* @k10d FUN_10455f4a @ 0x10455f4a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_158_5f4a(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x158);
}

/* @k10d FUN_10455f54 @ 0x10455f54
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_9c_5f54(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x9c);
}

/* @k10d FUN_10455f5c @ 0x10455f5c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_a0_5f5c(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0xa0);
}

/* @k10d FUN_10455f64 @ 0x10455f64
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_a4_5f64(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0xa4);
}

/* @k10d FUN_10455f6c @ 0x10455f6c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_a8_5f6c(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0xa8);
}

/* @k10d FUN_10455f74 @ 0x10455f74
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_ac_5f74(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0xac);
}

/* @k10d FUN_10455f7c @ 0x10455f7c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_15c_5f7c(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x15c);
}

/* @k10d FUN_10455f86 @ 0x10455f86
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_160_5f86(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x160);
}

/* @k10d FUN_10455f90 @ 0x10455f90
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_164_5f90(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x164);
}

/* @k10d FUN_10455f9a @ 0x10455f9a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_168_5f9a(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x168);
}

/* @k10d FUN_10455fa4 @ 0x10455fa4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_16c_5fa4(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x16c);
}

/* @k10d FUN_10455fae @ 0x10455fae
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_1b0_5fae(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x1b0);
}

/* @k10d FUN_10455fb8 @ 0x10455fb8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_1b4_5fb8(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x1b4);
}

/* @k10d FUN_10455fc2 @ 0x10455fc2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_1b8_5fc2(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x1b8);
}

/* @k10d FUN_10455fcc @ 0x10455fcc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_1bc_5fcc(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x1bc);
}

/* @k10d FUN_10455fd6 @ 0x10455fd6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_1c0_5fd6(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x1c0);
}

/* @k10d FUN_10455fe0 @ 0x10455fe0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_1c4_5fe0(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x1c4);
}

/* @k10d FUN_10455fea @ 0x10455fea
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_1c8_5fea(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x1c8);
}

/* @k10d FUN_10455ff4 @ 0x10455ff4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_1cc_5ff4(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x1cc);
}

/* @k10d FUN_10455ffe @ 0x10455ffe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_1d0_5ffe(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x1d0);
}

/* @k10d FUN_10456008 @ 0x10456008
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_1d4_6008(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x1d4);
}

/* @k10d FUN_10456012 @ 0x10456012
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_b0_6012(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0xb0);
}

/* @k10d FUN_1045601a @ 0x1045601a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_b4_601a(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0xb4);
}

/* @k10d FUN_10456022 @ 0x10456022
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_b8_6022(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0xb8);
}

/* @k10d FUN_1045602a @ 0x1045602a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_bc_602a(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0xbc);
}

/* @k10d FUN_10456032 @ 0x10456032
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_c0_6032(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0xc0);
}

/* @k10d FUN_1045603a @ 0x1045603a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_c4_603a(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0xc4);
}

/* @k10d FUN_10456042 @ 0x10456042
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_174_6042(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x174);
}

/* @k10d FUN_1045604c @ 0x1045604c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_178_604c(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x178);
}

/* @k10d FUN_10456056 @ 0x10456056
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_17c_6056(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x17c);
}

/* @k10d FUN_10456060 @ 0x10456060
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_180_6060(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x180);
}

/* @k10d FUN_1045606a @ 0x1045606a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_word 0x104557d2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t prime_ccd_ch_reg_184_606a(int *param_1)
{
  return *(uint32_t *)(*param_1 + 0x184);
}

/* @k10d alloc_and_init_pointer_slot @ 0x10456074
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Allocates a 4-byte heap slot (or reuses a provided one) and stores a 0x4000xxxx value
 *   selected by param_2.
 * summary:
 *   If param_1 is NULL it calls heap_alloc(4); on success it writes 0x40000000, 0x40004000,
 *   or 0x40008000 into the slot based on param_2 (0,1,2), defaulting to 0x40000000
 *   otherwise. The function returns void, so the allocated pointer is not returned to the
 *   caller. The stored values are not tied to any known MMIO region in the brief, so their
 *   semantic role is unclear.
 * @end */

void prime_ccd_sub_stat_init(uint32_t *param_1, int param_2)
{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)4), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    if (param_2 == 1) {
      *param_1 = 0x40004000;
    }
    else if (param_2 == 2) {
      *param_1 = 0x40008000;
    }
    else {
      *param_1 = 0x40000000;
    }
  }
  return;
}

/* @k10d FUN_104560d0 @ 0x104560d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_slot 0x10456074)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_28_60d0(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x28) = param_2 & 0xfff;
  return;
}

/* @k10d FUN_104560ee @ 0x104560ee
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_slot 0x10456074)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_2a_60ee(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x2a) = param_2 & 0xfff;
  return;
}

/* @k10d FUN_1045610c @ 0x1045610c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_slot 0x10456074)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_2c_610c(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x2c) = param_2 & 0xffc;
  return;
}

/* @k10d FUN_1045612a @ 0x1045612a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_slot 0x10456074)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_36_612a(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x36) = param_2 & 0xffc;
  return;
}

/* @k10d FUN_10456148 @ 0x10456148
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_slot 0x10456074)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_2e_6148(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x2e) = *(ushort *)(*param_1 + 0x2e) & 0xf0ff | param_2;
  return;
}

/* @k10d FUN_1045616c @ 0x1045616c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_slot 0x10456074)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_2e_616c(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 0x2e) & 0xf00;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x10;
  }
  *(ushort *)(*param_1 + 0x2e) = uVar1;
  return;
}

/* @k10d FUN_104561a8 @ 0x104561a8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_slot 0x10456074)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_58_61a8(int *param_1,short param_2)
{
  *(ushort *)(*param_1 + 0x58) = *(ushort *)(*param_1 + 0x58) & 0x3f | param_2 << 6;
  return;
}

/* @k10d FUN_104561bc @ 0x104561bc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_slot 0x10456074)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_58_61bc(int *param_1,short param_2)
{
  *(ushort *)(*param_1 + 0x58) = *(ushort *)(*param_1 + 0x58) & 0xcf | param_2 << 4;
  return;
}

/* @k10d FUN_104561d0 @ 0x104561d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_slot 0x10456074)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_58_61d0(int *param_1,short param_2)
{
  *(ushort *)(*param_1 + 0x58) = *(ushort *)(*param_1 + 0x58) & 0xf3 | param_2 << 2;
  return;
}

/* @k10d FUN_104561e4 @ 0x104561e4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_slot 0x10456074)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_58_61e4(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x58) = *(ushort *)(*param_1 + 0x58) & 0xfc | param_2;
  return;
}

/* @k10d FUN_10456226 @ 0x10456226
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_slot 0x10456074)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_10a_6226(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x10a) = *(ushort *)(*param_1 + 0x10a) & 0x1ffe | param_2;
  return;
}

/* @k10d FUN_1045624c @ 0x1045624c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_slot 0x10456074)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_10c_624c(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x10c) = *(ushort *)(*param_1 + 0x10c) & 0x1ffe | param_2;
  return;
}

/* @k10d FUN_10456272 @ 0x10456272
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_slot 0x10456074)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_10a_6272(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x10a) = *(ushort *)(*param_1 + 0x10a) & 0xe000 | param_2;
  return;
}

/* @k10d FUN_10456298 @ 0x10456298
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_slot 0x10456074)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_10c_6298(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x10c) = *(ushort *)(*param_1 + 0x10c) & 0xe000 | param_2;
  return;
}

/* @k10d FUN_104562be @ 0x104562be
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_10456298 0x10456298)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

int prime_ccd_ch_reg_2000_62be(int *param_1)
{
  return *param_1 + 0x2000;
}

/* @k10d FUN_104567be @ 0x104567be
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 82 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_40_67be(int *param_1,int param_2,int param_3)
{
  uint16_t uStack_a;
  
  uStack_a = 0;
  if (param_2 != 0) {
    uStack_a = 0x4000;
  }
  if (param_3 != 0) {
    uStack_a = uStack_a | 0x1000;
  }
  *(ushort *)(*param_1 + 0x40) = *(ushort *)(*param_1 + 0x40) & 0xfff | uStack_a | 0x800;
  return;
}

/* @k10d FUN_10456860 @ 0x10456860
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 50 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_40_6860(int *param_1,int param_2)
{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = *(ushort *)(*param_1 + 0x40) & 0xfbfd;
  uVar2 = uVar1 | 0x800;
  if (param_2 != 0) {
    uVar2 = uVar1 | 0xc00;
  }
  *(ushort *)(*param_1 + 0x40) = uVar2;
  return;
}

/* @k10d FUN_104568a6 @ 0x104568a6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_40_68a6(int *param_1,short param_2)
{
  *(ushort *)(*param_1 + 0x40) = *(ushort *)(*param_1 + 0x40) & 0xfcfd | 0x800 | param_2 << 8;
  return;
}

/* @k10d FUN_104568dc @ 0x104568dc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_40_68dc(int *param_1,int param_2)
{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = *(ushort *)(*param_1 + 0x40) & 0xff7d;
  uVar2 = uVar1 | 0x800;
  if (param_2 == 0) {
    uVar2 = uVar1 | 0x880;
  }
  *(ushort *)(*param_1 + 0x40) = uVar2;
  return;
}

/* @k10d FUN_1045691c @ 0x1045691c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_40_691c(int *param_1,int param_2)
{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = *(ushort *)(*param_1 + 0x40) & 0xffbd;
  uVar2 = uVar1 | 0x800;
  if (param_2 == 0) {
    uVar2 = uVar1 | 0x840;
  }
  *(ushort *)(*param_1 + 0x40) = uVar2;
  return;
}

/* @k10d FUN_1045695c @ 0x1045695c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 48 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_40_695c(int *param_1,int param_2)
{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = *(ushort *)(*param_1 + 0x40) & 0xffdd;
  uVar2 = uVar1 | 0x800;
  if (param_2 != 0) {
    uVar2 = uVar1 | 0x820;
  }
  *(ushort *)(*param_1 + 0x40) = uVar2;
  return;
}

/* @k10d FUN_1045699e @ 0x1045699e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 48 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_40_699e(int *param_1,int param_2)
{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = *(ushort *)(*param_1 + 0x40) & 0xffed;
  uVar2 = uVar1 | 0x800;
  if (param_2 != 0) {
    uVar2 = uVar1 | 0x810;
  }
  *(ushort *)(*param_1 + 0x40) = uVar2;
  return;
}

/* @k10d FUN_104569e0 @ 0x104569e0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_40_69e0(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x40) = *(ushort *)(*param_1 + 0x40) & 0xfff1 | 0x800 | param_2;
  return;
}

/* @k10d FUN_10456a10 @ 0x10456a10
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 48 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_40_6a10(int *param_1,int param_2)
{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = *(ushort *)(*param_1 + 0x40) & 0xfffc;
  uVar2 = uVar1 | 0x800;
  if (param_2 != 0) {
    uVar2 = uVar1 | 0x801;
  }
  *(ushort *)(*param_1 + 0x40) = uVar2;
  return;
}

/* @k10d FUN_10456a52 @ 0x10456a52
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_42_6a52(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x42) = param_2 & 0xfff;
  return;
}

/* @k10d FUN_10456a70 @ 0x10456a70
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_44_6a70(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x44) = param_2 & 0xfff;
  return;
}

/* @k10d FUN_10456a8e @ 0x10456a8e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_48_6a8e(int *param_1,uint param_2)
{
  *(uint *)(*param_1 + 0x48) = param_2 & 0x3ffffff0;
  return;
}

/* @k10d FUN_10456aae @ 0x10456aae
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_4c_6aae(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x4c) = param_2 & 0xffe;
  return;
}

/* @k10d FUN_10456acc @ 0x10456acc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_4e_6acc(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x4e) = param_2 & 0x1ffe;
  return;
}

/* @k10d FUN_10456aea @ 0x10456aea
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_50_6aea(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x50) = param_2 & 0x3ff8;
  return;
}

/* @k10d FUN_10456b08 @ 0x10456b08
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_74_6b08(int *param_1,uint param_2)
{
  *(uint *)(*param_1 + 0x74) = param_2 & 0x7fff0;
  return;
}

/* @k10d FUN_10456b24 @ 0x10456b24
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_54_6b24(int *param_1,ushort param_2,ushort param_3)
{
  *(ushort *)(*param_1 + 0x54) = (param_3 & 0x1e) << 8 | param_2 & 0x1e;
  return;
}

/* @k10d FUN_10456b64 @ 0x10456b64
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_56_6b64(int *param_1,ushort param_2,ushort param_3)
{
  *(ushort *)(*param_1 + 0x56) = param_3 & 0xffe;
  *(ushort *)(*param_1 + 0x58) = param_2 & 0x1ffe;
  return;
}

/* @k10d FUN_10456b96 @ 0x10456b96
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_5a_6b96(int *param_1,ushort param_2,ushort param_3)
{
  *(ushort *)(*param_1 + 0x5a) = (param_3 & 0x1f) << 8 | param_2 & 0x3f;
  return;
}

/* @k10d FUN_10456bd6 @ 0x10456bd6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_5c_6bd6(int *param_1,uint32_t *param_2,uint32_t param_3)
{
  *(uint32_t *)(*param_1 + 0x5c) = param_3;
  *(uint32_t *)(*param_1 + 0x60) = *param_2;
  *(uint32_t *)(*param_1 + 100) = param_2[1];
  return;
}

/* @k10d FUN_10456c10 @ 0x10456c10
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_68_6c10(int *param_1,uint param_2)
{
  *(uint *)(*param_1 + 0x68) = param_2 & 0x3ffffff0;
  return;
}

/* @k10d FUN_10456c30 @ 0x10456c30
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_and_init_pointer_field 0x10456748)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_6c_6c30(int *param_1,uint param_2)
{
  *(uint *)(*param_1 + 0x6c) = param_2 & 0x3ffffff0;
  return;
}

/* @k10d alloc_pointer_with_index @ 0x10456c6c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_ccd_rd_ch_init(uint32_t *param_1, int param_2)
{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)4), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    if (param_2 == 1) {
      *param_1 = 0x4000c700;
    }
    else if (param_2 == 2) {
      *param_1 = 0x4000c800;
    }
    else {
      *param_1 = 0x4000c600;
    }
  }
  return;
}

/* @k10d FUN_10456cc8 @ 0x10456cc8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_pointer_with_index 0x10456c6c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_20_6cc8(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 0x20) & 0x31c0;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x4000;
  }
  *(ushort *)(*param_1 + 0x20) = uVar1;
  return;
}

/* @k10d FUN_10456cf4 @ 0x10456cf4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_10456cc8 0x10456cc8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

bool prime_ccd_ch_reg_20_6cf4(int *param_1)
{
  return (*(ushort *)(*param_1 + 0x20) & 0xc000) == 0xc000;
}

/* @k10d FUN_10456d0a @ 0x10456d0a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_pointer_with_index 0x10456c6c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_20_6d0a(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 0x20) & 0xc1c0;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x1000;
  }
  *(ushort *)(*param_1 + 0x20) = uVar1;
  return;
}

/* @k10d FUN_10456d36 @ 0x10456d36
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_10456d0a 0x10456d0a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

bool prime_ccd_ch_reg_20_6d36(int *param_1)
{
  return (*(ushort *)(*param_1 + 0x20) & 0x3000) == 0x3000;
}

/* @k10d FUN_10456d4c @ 0x10456d4c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_pointer_with_index 0x10456c6c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_20_6d4c(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 0x20) & 0xf0c0;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x100;
  }
  *(ushort *)(*param_1 + 0x20) = uVar1;
  return;
}

/* @k10d FUN_10456d8c @ 0x10456d8c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_pointer_with_index 0x10456c6c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_20_6d8c(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 0x20) & 0xf140;
  if (param_2 == 0) {
    uVar1 = uVar1 | 0x80;
  }
  *(ushort *)(*param_1 + 0x20) = uVar1;
  return;
}

/* @k10d FUN_10456dc6 @ 0x10456dc6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_pointer_with_index 0x10456c6c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_20_6dc6(int *param_1,int param_2)
{
  ushort uVar1;
  
  uVar1 = *(ushort *)(*param_1 + 0x20) & 0xf180;
  if (param_2 == 0) {
    uVar1 = uVar1 | 0x40;
  }
  *(ushort *)(*param_1 + 0x20) = uVar1;
  return;
}

/* @k10d FUN_10456e00 @ 0x10456e00
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_pointer_with_index 0x10456c6c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_22_6e00(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x22) = param_2 & 0x3fff;
  return;
}

/* @k10d FUN_10456e1e @ 0x10456e1e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_pointer_with_index 0x10456c6c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_24_6e1e(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x24) = param_2 & 0xfff;
  return;
}

/* @k10d FUN_10456e3c @ 0x10456e3c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_pointer_with_index 0x10456c6c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_26_6e3c(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x26) = param_2 & 0xfff;
  return;
}

/* @k10d FUN_10456e5a @ 0x10456e5a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_pointer_with_index 0x10456c6c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_28_6e5a(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x28) = param_2 & 0xffe;
  return;
}

/* @k10d FUN_10456e78 @ 0x10456e78
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_pointer_with_index 0x10456c6c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_2a_6e78(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0x2a) = param_2 & 0x1ffc;
  return;
}

/* @k10d FUN_10456e96 @ 0x10456e96
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_pointer_with_index 0x10456c6c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_2c_6e96(int *param_1,uint param_2)
{
  *(uint *)(*param_1 + 0x2c) = param_2 & 0x3ffffff0;
  return;
}

/* @k10d FUN_10456eb6 @ 0x10456eb6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after alloc_pointer_with_index 0x10456c6c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void prime_ccd_ch_reg_30_6eb6(int *param_1,uint param_2)
{
  *(uint *)(*param_1 + 0x30) = param_2 & 0x7ffffc0;
  return;
}

/* @k10d FUN_10456ed6 @ 0x10456ed6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_10456eb6 0x10456eb6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint prime_ccd_ch_reg_34_6ed6(int *param_1)
{
  return *(uint *)(*param_1 + 0x34) & 0x3ffffff;
}

/* @k10d FUN_10456ee6 @ 0x10456ee6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_10456eb6 0x10456eb6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint prime_ccd_ch_reg_38_6ee6(int *param_1)
{
  return *(uint *)(*param_1 + 0x38) & 0x7fffffe;
}
