#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"
#include "prime_resize_dma_driver.h"

/* @k10d prime_resize_dma_driver_new @ 0x10458336
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a29b4; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a29b4 (vtable 0x105a29b4, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105a29b4; returns param_1
 * @end */

PrimeResizeDmaDriver * prime_resize_dma_driver_new(PrimeResizeDmaDriver *self)

{
  if ((self != (PrimeResizeDmaDriver *)0x0) ||
     (self = (PrimeResizeDmaDriver *)heap_alloc((void *)sizeof(PrimeResizeDmaDriver)), self != (PrimeResizeDmaDriver *)0x0)) {
    irq_source_driver_base_new(&self->base);
    self->base.base.vtable = 0x105a29b4/*ROM*/;
    self->base.irq_slot.vtable = 0x105a29e4/*ROM*/;
  }
  return self;
}

/* @k10d prime_resize_dma_driver_delete @ 0x10458376
 * name: verified (structural evidence: stores vtable 0x105a29b4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a29b4 (vtable 0x105a29b4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a29b4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void prime_resize_dma_driver_delete(PrimeResizeDmaDriver *self,uint32_t flags)

{
  if (self != (PrimeResizeDmaDriver *)0x0) {
    self->base.base.vtable = 0x105a29b4/*ROM*/;
    self->base.irq_slot.vtable = 0x105a29e4/*ROM*/;
    irq_source_driver_base_delete(&self->base,0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d prime_resize_dma_driver_vslot2_ret1 @ 0x104583b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

uint32_t prime_resize_dma_driver_vslot2_ret1(void)

{
  return 1;
}

/* @k10d prime_resize_dma_driver_vslot3_ret1 @ 0x104583bc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 with no side effects.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is identified as virtual
 *   method slot 3 of class cls_105a29b4, but its body contains no logic, memory access, or
 *   calls to other functions. The role of this specific virtual method within the class
 *   hierarchy cannot be determined from the pseudocode alone.
 * @end */

uint32_t prime_resize_dma_driver_vslot3_ret1(void)

{
  return 1;
}

/* @k10d prime_resize_dma_driver_vslot_noop_104583c0 @ 0x104583c0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after return_true_stub_104583bc 0x104583bc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t prime_resize_dma_driver_vslot_noop_104583c0(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d prime_resize_dma_driver_handle_irq @ 0x104583c2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 2 of the object stored at offset 8 of the given object.
 * summary:
 *   Takes an object pointer in param_1, loads the member pointer at offset 8, and
 *   dispatches to virtual slot 2 of class cls_1059e408 via irq_source_slot_dispatch. This is
 *   a one-line wrapper in the rtos_wrappers_and_heap module that forwards a call to a
 *   nested object's second virtual method. No other side effects are visible.
 * @end */

void prime_resize_dma_driver_handle_irq(PrimeResizeDmaDriver *self,uint32_t arg)

{
  irq_source_slot_dispatch(&self->base.irq_slot,arg);
  return;
}

/* @k10d prime_resize_dma_set_run @ 0x104583d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_resize_dma_set_run(PrimeResizeDmaDriver *self,int32_t param_2)

{
  if (param_2 == 0) {
    _DAT_400a0000 = 0;
  }
  else {
    _DAT_400a0000 = 0x4000;
  }
  return;
}

/* @k10d prime_resize_dma_set_channel_bits @ 0x10458400
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes a 16-bit value into the lower 12 bits of the MMIO register at 0x400a0020.
 * summary:
 *   The function performs a read-modify-write on the global variable _DAT_400a0020, which
 *   resides in the 0x400a0000 MMIO region. It masks out the lower 12 bits (0xf0f) and ORs
 *   in the 16-bit parameter param_2, effectively updating a specific bitfield within that
 *   register. The function takes an unused first parameter (param_1) and returns void. No
 *   other side effects or kernel calls are observed.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_resize_dma_set_channel_bits(PrimeResizeDmaDriver *self,uint16_t param_2)

{
  _DAT_400a0020 = param_2 | _DAT_400a0020 & 0xcf00;
  return;
}

/* @k10d prime_resize_dma_set_mode_bits @ 0x10458432
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes the lower 3 bits of param_2 into bits 12-14 of the global at 0x400a0020.
 * summary:
 *   The function performs a read-modify-write on the global variable _DAT_400a0020. It
 *   masks out bits 12, 13, and 14 (using mask 0x7000) and replaces them with the value of
 *   param_2. No other bits in the global are modified. The role of the global at 0x400a0020
 *   is not determinable from the provided context.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_resize_dma_set_mode_bits(PrimeResizeDmaDriver *self,uint16_t param_2)

{
  _DAT_400a0020 = _DAT_400a0020 & 0x7000 | param_2;
  return;
}

/* @k10d prime_resize_dma_set_mode_flag_bit14 @ 0x10458466
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_resize_dma_set_mode_flag_bit14(PrimeResizeDmaDriver *self,int32_t param_2)

{
  if (param_2 == 0) {
    _DAT_400a0020 = _DAT_400a0020 & 0xbfff;
  }
  else {
    _DAT_400a0020 = _DAT_400a0020 | 0x4000;
  }
  return;
}

/* @k10d prime_resize_dma_set_src_stride @ 0x104584aa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_resize_dma_set_src_stride(PrimeResizeDmaDriver *self,uint16_t param_2)

{
  _DAT_400a0002 = param_2 & 0x1ff0;
  return;
}

/* @k10d prime_resize_dma_set_src_width @ 0x104584cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_resize_dma_set_src_width(PrimeResizeDmaDriver *self,uint16_t param_2)

{
  _DAT_400a0004 = param_2 & 0x1ff8;
  return;
}

/* @k10d prime_resize_dma_set_src_height @ 0x104584ee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_resize_dma_set_src_height(PrimeResizeDmaDriver *self,uint16_t param_2)

{
  _DAT_400a0006 = param_2 & 0xff8;
  return;
}

/* @k10d prime_resize_dma_set_src_addr @ 0x10458510
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_resize_dma_set_src_addr(PrimeResizeDmaDriver *self,uint32_t param_2)

{
  _DAT_400a0008 = param_2 & 0x3ffffff0;
  return;
}

/* @k10d prime_resize_dma_set_dst_stride @ 0x10458534
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_resize_dma_set_dst_stride(PrimeResizeDmaDriver *self,uint16_t param_2)

{
  _DAT_400a0012 = param_2 & 0x1ff0;
  return;
}

/* @k10d prime_resize_dma_set_dst_addr @ 0x10458556
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void prime_resize_dma_set_dst_addr(PrimeResizeDmaDriver *self,uint32_t param_2)

{
  _DAT_400a0018 = param_2 & 0x3ffffff0;
  return;
}

/* @k10d prime_resize_dma_write_lut_a @ 0x1045857a
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Dispatches a heap operation to one of four sub-handlers based on a type code in
 *   param_2.
 * summary:
 *   Checks that param_3 is non-zero, then branches on param_2 (0, 0x1000, 0x2000, 0x3000)
 *   to call one of four neighboring functions, passing param_1 and param_3. The source
 *   module is identified as rtos_wrappers_and_heap, and the four-way dispatch pattern is
 *   consistent with routing different heap or kernel object operations. The specific roles
 *   of the four callees are not yet named, so the exact heap operation type cannot be
 *   determined.
 * @end */

void prime_resize_dma_write_lut_a(PrimeResizeDmaDriver *self,int32_t param_2,const uint16_t *param_3)

{
  if (param_3 != 0) {
    if (param_2 == 0) {
      prime_resize_dma_write_lut_a_ch0(self,param_3);
    }
    else if (param_2 == 0x1000) {
      prime_resize_dma_write_lut_a_ch1(self,param_3);
    }
    else if (param_2 == 0x2000) {
      prime_resize_dma_write_lut_a_ch2(self,param_3);
    }
    else if (param_2 == 0x3000) {
      prime_resize_dma_write_lut_a_ch3(self,param_3);
    }
  }
  return;
}

/* @k10d prime_resize_dma_read_lut_a @ 0x104585bc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Dispatches to one of four RTOS wrapper functions based on the value of param_2 when
 *   param_3 is non-zero.
 * summary:
 *   The function acts as a simple switch dispatcher. It checks if param_3 is non-zero, then
 *   branches on param_2 to call one of four adjacent functions
 *   (copy_sixteen_bytes_from_mmio_10458764, copy_sixteen_bytes_from_mmio_104587aa,
 *   copy_sixteen_bytes_from_mmio_104587f0, copy_mmio_block_to_buffer_1045883e)
 *   corresponding to values 0, 0x1000, 0x2000, and 0x3000 respectively. Given the module
 *   context (rtos_wrappers_and_heap), these callees likely represent specific kernel
 *   operations or heap management routines, but their exact roles are not defined in the
 *   provided callee list.
 * @end */

void prime_resize_dma_read_lut_a(PrimeResizeDmaDriver *self,int32_t param_2,uint16_t *param_3)

{
  if (param_3 != 0) {
    if (param_2 == 0) {
      prime_resize_dma_read_lut_a_ch0(self,param_3);
    }
    else if (param_2 == 0x1000) {
      prime_resize_dma_read_lut_a_ch1(self,param_3);
    }
    else if (param_2 == 0x2000) {
      prime_resize_dma_read_lut_a_ch2(self,param_3);
    }
    else if (param_2 == 0x3000) {
      prime_resize_dma_read_lut_a_ch3(self,param_3);
    }
  }
  return;
}

/* @k10d prime_resize_dma_write_lut_a_ch0 @ 0x104585fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_resize_dma_write_lut_a_ch0(PrimeResizeDmaDriver *self,const uint16_t *table)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xf;
  iVar1 = 0;
  do {
    *(ushort *)(iVar1 + 0x400a0100) = *(ushort *)(iVar1 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0102) = *(ushort *)(iVar1 + 2 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0104) = *(ushort *)(iVar1 + 4 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0106) = *(ushort *)((uintptr_t)table + iVar1 + 6) & 0x3ff;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 8;
  } while (-1 < iVar2);
  return;
}

/* @k10d prime_resize_dma_write_lut_a_ch1 @ 0x10458650
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_resize_dma_write_lut_a_ch1(PrimeResizeDmaDriver *self,const uint16_t *table)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xf;
  iVar1 = 0;
  do {
    *(ushort *)(iVar1 + 0x400a0300) = *(ushort *)(iVar1 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0302) = *(ushort *)(iVar1 + 2 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0304) = *(ushort *)(iVar1 + 4 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0306) = *(ushort *)((uintptr_t)table + iVar1 + 6) & 0x3ff;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 8;
  } while (-1 < iVar2);
  return;
}

/* @k10d prime_resize_dma_write_lut_a_ch2 @ 0x104586ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_resize_dma_write_lut_a_ch2(PrimeResizeDmaDriver *self,const uint16_t *table)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xf;
  iVar1 = 0;
  do {
    *(ushort *)(iVar1 + 0x400a0500) = *(ushort *)(iVar1 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0502) = *(ushort *)(iVar1 + 2 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0504) = *(ushort *)(iVar1 + 4 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0506) = *(ushort *)((uintptr_t)table + iVar1 + 6) & 0x3ff;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 8;
  } while (-1 < iVar2);
  return;
}

/* @k10d prime_resize_dma_write_lut_a_ch3 @ 0x10458708
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_resize_dma_write_lut_a_ch3(PrimeResizeDmaDriver *self,const uint16_t *table)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xf;
  iVar1 = 0;
  do {
    *(ushort *)(iVar1 + 0x400a0700) = *(ushort *)(iVar1 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0702) = *(ushort *)(iVar1 + 2 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0704) = *(ushort *)(iVar1 + 4 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0706) = *(ushort *)((uintptr_t)table + iVar1 + 6) & 0x3ff;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 8;
  } while (-1 < iVar2);
  return;
}

/* @k10d prime_resize_dma_read_lut_a_ch0 @ 0x10458764
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_resize_dma_read_lut_a_ch0(PrimeResizeDmaDriver *self,uint16_t *table)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xf;
  iVar1 = 0;
  do {
    *(uint16_t *)(iVar1 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0100);
    *(uint16_t *)(iVar1 + 2 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0102);
    *(uint16_t *)(iVar1 + 4 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0104);
    *(uint16_t *)((uintptr_t)table + iVar1 + 6) = *(uint16_t *)(iVar1 + 0x400a0106);
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 8;
  } while (-1 < iVar2);
  return;
}

/* @k10d prime_resize_dma_read_lut_a_ch1 @ 0x104587aa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

__attribute__((noipa))
void prime_resize_dma_read_lut_a_ch1(PrimeResizeDmaDriver *self,uint16_t *table)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xf;
  iVar1 = 0;
  do {
    *(uint16_t *)(iVar1 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0100);
    *(uint16_t *)(iVar1 + 2 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0102);
    *(uint16_t *)(iVar1 + 4 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0104);
    *(uint16_t *)((uintptr_t)table + iVar1 + 6) = *(uint16_t *)(iVar1 + 0x400a0106);
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 8;
  } while (-1 < iVar2);
  return;
}

/* @k10d prime_resize_dma_read_lut_a_ch2 @ 0x104587f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_resize_dma_read_lut_a_ch2(PrimeResizeDmaDriver *self,uint16_t *table)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xf;
  iVar1 = 0;
  do {
    *(uint16_t *)(iVar1 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0500);
    *(uint16_t *)(iVar1 + 2 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0502);
    *(uint16_t *)(iVar1 + 4 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0504);
    *(uint16_t *)((uintptr_t)table + iVar1 + 6) = *(uint16_t *)(iVar1 + 0x400a0506);
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 8;
  } while (-1 < iVar2);
  return;
}

/* @k10d prime_resize_dma_read_lut_a_ch3 @ 0x1045883e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Copies 64 bytes from MMIO region 0x400a0700 into a caller-provided buffer.
 * summary:
 *   The function iterates 16 times, reading 4 bytes (two 16-bit words) from consecutive
 *   offsets starting at 0x400a0700 and writing them to (uintptr_t)table. The source address
 *   0x400a0700 is not listed in the Tier 1 memory map, so its specific peripheral role is
 *   unknown. No kernel calls or other callees are made; it is a pure memory-to-memory copy
 *   from an MMIO region.
 * @end */

void prime_resize_dma_read_lut_a_ch3(PrimeResizeDmaDriver *self,uint16_t *table)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xf;
  iVar1 = 0;
  do {
    *(uint16_t *)(iVar1 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0700);
    *(uint16_t *)(iVar1 + 2 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0702);
    *(uint16_t *)(iVar1 + 4 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0704);
    *(uint16_t *)((uintptr_t)table + iVar1 + 6) = *(uint16_t *)(iVar1 + 0x400a0706);
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 8;
  } while (-1 < iVar2);
  return;
}

/* @k10d prime_resize_dma_write_lut_b @ 0x1045888c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Dispatches a heap operation to one of four sub-handlers based on the operation code in
 *   param_2.
 * summary:
 *   Acts as a switch dispatcher for heap management routines within the
 *   rtos_wrappers_and_heap module. It checks if param_3 is non-zero and then routes to
 *   write_10_words_to_mmio_block_10458910, write_10_words_to_mmio_block_10458972,
 *   write_10_words_to_mmio_block_104589e4, or write_masked_words_to_mmio_block depending on
 *   whether param_2 is 0, 0x1000, 0x2000, or 0x3000 respectively. The specific heap
 *   operations (e.g., alloc, free, realloc) are not identifiable from the pseudocode alone,
 *   so a generic dispatch name is used.
 * @end */

void prime_resize_dma_write_lut_b(PrimeResizeDmaDriver *self,int32_t param_2,const uint16_t *param_3)

{
  if (param_3 != 0) {
    if (param_2 == 0) {
      prime_resize_dma_write_lut_b_ch0(self,param_3);
    }
    else if (param_2 == 0x1000) {
      prime_resize_dma_write_lut_b_ch1(self,param_3);
    }
    else if (param_2 == 0x2000) {
      prime_resize_dma_write_lut_b_ch2(self,param_3);
    }
    else if (param_2 == 0x3000) {
      prime_resize_dma_write_lut_b_ch3(self,param_3);
    }
  }
  return;
}

/* @k10d prime_resize_dma_read_lut_b @ 0x104588ce
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Dispatches to one of four RTOS wrapper functions based on the value of param_2 when
 *   param_3 is non-zero.
 * summary:
 *   The function acts as a switch dispatcher for RTOS kernel operations. It checks if
 *   param_3 is non-zero, then selects a specific wrapper function
 *   (copy_sixteen_bytes_from_mmio_10458ac8, copy_sixteen_bytes_from_mmio_10458b1a,
 *   copy_mmio_block_to_buffer_10458b7c, or copy_mmio_block_to_buffer_10458bde) based on
 *   whether param_2 equals 0, 0x1000, 0x2000, or 0x3000 respectively. This pattern is
 *   consistent with the module's role of providing one-call wrappers for kernel primitives.
 * @end */

void prime_resize_dma_read_lut_b(PrimeResizeDmaDriver *self,int32_t param_2,uint16_t *param_3)

{
  if (param_3 != 0) {
    if (param_2 == 0) {
      prime_resize_dma_read_lut_b_ch0(self,param_3);
    }
    else if (param_2 == 0x1000) {
      prime_resize_dma_read_lut_b_ch1(self,param_3);
    }
    else if (param_2 == 0x2000) {
      prime_resize_dma_read_lut_b_ch2(self,param_3);
    }
    else if (param_2 == 0x3000) {
      prime_resize_dma_read_lut_b_ch3(self,param_3);
    }
  }
  return;
}

/* @k10d prime_resize_dma_write_lut_b_ch0 @ 0x10458910
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_resize_dma_write_lut_b_ch0(PrimeResizeDmaDriver *self,const uint16_t *table)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = 0;
  iVar2 = 0xe;
  do {
    iVar3 = iVar2;
    *(ushort *)(iVar1 + 0x400a0180) = *(ushort *)(iVar1 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0182) = *(ushort *)(iVar1 + 2 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0184) = *(ushort *)((uintptr_t)table + iVar1 + 4) & 0x3ff;
    iVar2 = iVar3 + -3;
    iVar1 = iVar1 + 6;
  } while (-1 < iVar2);
  iVar3 = iVar3 + -1;
  do {
    *(ushort *)(iVar1 + 0x400a0180) = *(ushort *)((uintptr_t)table + iVar1) & 0x3ff;
    iVar3 = iVar3 + -1;
    iVar1 = iVar1 + 2;
  } while (-1 < iVar3);
  return;
}

/* @k10d prime_resize_dma_write_lut_b_ch1 @ 0x10458972
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_resize_dma_write_lut_b_ch1(PrimeResizeDmaDriver *self,const uint16_t *table)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = 0;
  iVar2 = 0xe;
  do {
    iVar3 = iVar2;
    *(ushort *)(iVar1 + 0x400a0380) = *(ushort *)(iVar1 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0382) = *(ushort *)(iVar1 + 2 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0384) = *(ushort *)((uintptr_t)table + iVar1 + 4) & 0x3ff;
    iVar2 = iVar3 + -3;
    iVar1 = iVar1 + 6;
  } while (-1 < iVar2);
  iVar3 = iVar3 + -1;
  do {
    *(ushort *)(iVar1 + 0x400a0380) = *(ushort *)((uintptr_t)table + iVar1) & 0x3ff;
    iVar3 = iVar3 + -1;
    iVar1 = iVar1 + 2;
  } while (-1 < iVar3);
  return;
}

/* @k10d prime_resize_dma_write_lut_b_ch2 @ 0x104589e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_resize_dma_write_lut_b_ch2(PrimeResizeDmaDriver *self,const uint16_t *table)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = 0;
  iVar2 = 0xe;
  do {
    iVar3 = iVar2;
    *(ushort *)(iVar1 + 0x400a0580) = *(ushort *)(iVar1 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0582) = *(ushort *)(iVar1 + 2 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0584) = *(ushort *)((uintptr_t)table + iVar1 + 4) & 0x3ff;
    iVar2 = iVar3 + -3;
    iVar1 = iVar1 + 6;
  } while (-1 < iVar2);
  iVar3 = iVar3 + -1;
  do {
    *(ushort *)(iVar1 + 0x400a0580) = *(ushort *)((uintptr_t)table + iVar1) & 0x3ff;
    iVar3 = iVar3 + -1;
    iVar1 = iVar1 + 2;
  } while (-1 < iVar3);
  return;
}

/* @k10d prime_resize_dma_write_lut_b_ch3 @ 0x10458a56
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_resize_dma_write_lut_b_ch3(PrimeResizeDmaDriver *self,const uint16_t *table)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = 0;
  iVar2 = 0xe;
  do {
    iVar3 = iVar2;
    *(ushort *)(iVar1 + 0x400a0780) = *(ushort *)(iVar1 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0782) = *(ushort *)(iVar1 + 2 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0784) = *(ushort *)((uintptr_t)table + iVar1 + 4) & 0x3ff;
    iVar2 = iVar3 + -3;
    iVar1 = iVar1 + 6;
  } while (-1 < iVar2);
  iVar3 = iVar3 + -1;
  do {
    *(ushort *)(iVar1 + 0x400a0780) = *(ushort *)((uintptr_t)table + iVar1) & 0x3ff;
    iVar3 = iVar3 + -1;
    iVar1 = iVar1 + 2;
  } while (-1 < iVar3);
  return;
}

/* @k10d prime_resize_dma_read_lut_b_ch0 @ 0x10458ac8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_resize_dma_read_lut_b_ch0(PrimeResizeDmaDriver *self,uint16_t *table)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = 0;
  iVar2 = 0xe;
  do {
    iVar3 = iVar2;
    *(uint16_t *)(iVar1 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0180);
    *(uint16_t *)(iVar1 + 2 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0182);
    *(uint16_t *)((uintptr_t)table + iVar1 + 4) = *(uint16_t *)(iVar1 + 0x400a0184);
    iVar2 = iVar3 + -3;
    iVar1 = iVar1 + 6;
  } while (-1 < iVar2);
  iVar3 = iVar3 + -1;
  do {
    *(uint16_t *)((uintptr_t)table + iVar1) = *(uint16_t *)(iVar1 + 0x400a0180);
    iVar3 = iVar3 + -1;
    iVar1 = iVar1 + 2;
  } while (-1 < iVar3);
  return;
}

/* @k10d prime_resize_dma_read_lut_b_ch1 @ 0x10458b1a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_resize_dma_read_lut_b_ch1(PrimeResizeDmaDriver *self,uint16_t *table)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = 0;
  iVar2 = 0xe;
  do {
    iVar3 = iVar2;
    *(uint16_t *)(iVar1 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0380);
    *(uint16_t *)(iVar1 + 2 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0382);
    *(uint16_t *)((uintptr_t)table + iVar1 + 4) = *(uint16_t *)(iVar1 + 0x400a0384);
    iVar2 = iVar3 + -3;
    iVar1 = iVar1 + 6;
  } while (-1 < iVar2);
  iVar3 = iVar3 + -1;
  do {
    *(uint16_t *)((uintptr_t)table + iVar1) = *(uint16_t *)(iVar1 + 0x400a0380);
    iVar3 = iVar3 + -1;
    iVar1 = iVar1 + 2;
  } while (-1 < iVar3);
  return;
}

/* @k10d prime_resize_dma_read_lut_b_ch2 @ 0x10458b7c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Copies 14 bytes from MMIO region 0x400a0580 into a caller-provided buffer.
 * summary:
 *   The function performs two loops to copy data from the fixed MMIO address 0x400a0580 to
 *   the buffer pointed to by (uintptr_t)table. The first loop copies 12 bytes (6 iterations of
 *   2-byte reads), and the second loop copies the remaining 2 bytes. The source address
 *   0x400a0580 is not listed in the verified memory regions in the project brief, so its
 *   specific hardware role is unknown. No kernel calls or other functions are invoked.
 * @end */

void prime_resize_dma_read_lut_b_ch2(PrimeResizeDmaDriver *self,uint16_t *table)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = 0;
  iVar2 = 0xe;
  do {
    iVar3 = iVar2;
    *(uint16_t *)(iVar1 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0580);
    *(uint16_t *)(iVar1 + 2 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0582);
    *(uint16_t *)((uintptr_t)table + iVar1 + 4) = *(uint16_t *)(iVar1 + 0x400a0584);
    iVar2 = iVar3 + -3;
    iVar1 = iVar1 + 6;
  } while (-1 < iVar2);
  iVar3 = iVar3 + -1;
  do {
    *(uint16_t *)((uintptr_t)table + iVar1) = *(uint16_t *)(iVar1 + 0x400a0580);
    iVar3 = iVar3 + -1;
    iVar1 = iVar1 + 2;
  } while (-1 < iVar3);
  return;
}

/* @k10d prime_resize_dma_read_lut_b_ch3 @ 0x10458bde
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Copies 16 bytes from MMIO region 0x400a0780 into a caller-provided buffer.
 * summary:
 *   The function performs two loops to copy data from the fixed MMIO address 0x400a0780 to
 *   the buffer pointed to by (uintptr_t)table. The first loop copies 12 bytes (6 bytes per
 *   iteration, 2 iterations) using 16-bit reads, and the second loop copies the remaining 4
 *   bytes (2 bytes per iteration, 2 iterations). The source address 0x400a0780 is not
 *   listed in the Tier 1 memory map, so its specific peripheral role is unknown. No kernel
 *   calls or other functions are invoked.
 * @end */

void prime_resize_dma_read_lut_b_ch3(PrimeResizeDmaDriver *self,uint16_t *table)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = 0;
  iVar2 = 0xe;
  do {
    iVar3 = iVar2;
    *(uint16_t *)(iVar1 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0780);
    *(uint16_t *)(iVar1 + 2 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0782);
    *(uint16_t *)((uintptr_t)table + iVar1 + 4) = *(uint16_t *)(iVar1 + 0x400a0784);
    iVar2 = iVar3 + -3;
    iVar1 = iVar1 + 6;
  } while (-1 < iVar2);
  iVar3 = iVar3 + -1;
  do {
    *(uint16_t *)((uintptr_t)table + iVar1) = *(uint16_t *)(iVar1 + 0x400a0780);
    iVar3 = iVar3 + -1;
    iVar1 = iVar1 + 2;
  } while (-1 < iVar3);
  return;
}

/* @k10d prime_resize_dma_write_lut_c @ 0x10458c40
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Dispatches a heap operation to one of four sub-handlers based on a type code in
 *   param_2.
 * summary:
 *   Checks that param_3 is non-zero, then branches on param_2 (0, 0x1000, 0x2000, 0x3000)
 *   to call one of four sibling functions in the rtos_wrappers_and_heap module. The callees
 *   are unnamed but reside in the same module as heap_alloc/heap_free and kernel wrappers,
 *   suggesting these are specific heap or memory management operations. No camera-specific
 *   subsystem is indicated by the code or module context.
 * @end */

void prime_resize_dma_write_lut_c(PrimeResizeDmaDriver *self,int32_t param_2,const uint16_t *param_3)

{
  if (param_3 != 0) {
    if (param_2 == 0) {
      prime_resize_dma_write_lut_c_ch0(self,param_3);
    }
    else if (param_2 == 0x1000) {
      prime_resize_dma_write_lut_c_ch1(self,param_3);
    }
    else if (param_2 == 0x2000) {
      prime_resize_dma_write_lut_c_ch2(self,param_3);
    }
    else if (param_2 == 0x3000) {
      prime_resize_dma_write_lut_c_ch3(self,param_3);
    }
  }
  return;
}

/* @k10d prime_resize_dma_read_lut_c @ 0x10458c82
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Dispatches to one of four RTOS wrapper functions based on param_2 when param_3 is non-
 *   zero.
 * summary:
 *   The function checks if param_3 is non-zero, then branches on param_2 (0, 0x1000,
 *   0x2000, 0x3000) to call one of four adjacent wrapper functions. It is located in the
 *   rtos_wrappers_and_heap module, which contains one-call wrappers that enter the kernel
 *   via TBR+0x2fc. The specific RTOS operation performed depends on which callee is
 *   invoked.
 * @end */

void prime_resize_dma_read_lut_c(PrimeResizeDmaDriver *self,int32_t param_2,uint16_t *param_3)

{
  if (param_3 != 0) {
    if (param_2 == 0) {
      prime_resize_dma_read_lut_c_ch0(self,param_3);
    }
    else if (param_2 == 0x1000) {
      prime_resize_dma_read_lut_c_ch1(self,param_3);
    }
    else if (param_2 == 0x2000) {
      prime_resize_dma_read_lut_c_ch2(self,param_3);
    }
    else if (param_2 == 0x3000) {
      prime_resize_dma_read_lut_c_ch3(self,param_3);
    }
  }
  return;
}

/* @k10d prime_resize_dma_write_lut_c_ch0 @ 0x10458cc4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_resize_dma_write_lut_c_ch0(PrimeResizeDmaDriver *self,const uint16_t *table)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xf;
  iVar1 = 0;
  do {
    *(ushort *)(iVar1 + 0x400a0200) = *(ushort *)(iVar1 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0202) = *(ushort *)(iVar1 + 2 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0204) = *(ushort *)(iVar1 + 4 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0206) = *(ushort *)((uintptr_t)table + iVar1 + 6) & 0x3ff;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 8;
  } while (-1 < iVar2);
  return;
}

/* @k10d prime_resize_dma_write_lut_c_ch1 @ 0x10458d20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_resize_dma_write_lut_c_ch1(PrimeResizeDmaDriver *self,const uint16_t *table)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xf;
  iVar1 = 0;
  do {
    *(ushort *)(iVar1 + 0x400a0400) = *(ushort *)(iVar1 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0402) = *(ushort *)(iVar1 + 2 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0404) = *(ushort *)(iVar1 + 4 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0406) = *(ushort *)((uintptr_t)table + iVar1 + 6) & 0x3ff;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 8;
  } while (-1 < iVar2);
  return;
}

/* @k10d prime_resize_dma_write_lut_c_ch2 @ 0x10458d7c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_resize_dma_write_lut_c_ch2(PrimeResizeDmaDriver *self,const uint16_t *table)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xf;
  iVar1 = 0;
  do {
    *(ushort *)(iVar1 + 0x400a0600) = *(ushort *)(iVar1 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0602) = *(ushort *)(iVar1 + 2 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0604) = *(ushort *)(iVar1 + 4 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0606) = *(ushort *)((uintptr_t)table + iVar1 + 6) & 0x3ff;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 8;
  } while (-1 < iVar2);
  return;
}

/* @k10d prime_resize_dma_write_lut_c_ch3 @ 0x10458dd8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_resize_dma_write_lut_c_ch3(PrimeResizeDmaDriver *self,const uint16_t *table)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xf;
  iVar1 = 0;
  do {
    *(ushort *)(iVar1 + 0x400a0800) = *(ushort *)(iVar1 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0802) = *(ushort *)(iVar1 + 2 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0804) = *(ushort *)(iVar1 + 4 + (uintptr_t)table) & 0x3ff;
    *(ushort *)(iVar1 + 0x400a0806) = *(ushort *)((uintptr_t)table + iVar1 + 6) & 0x3ff;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 8;
  } while (-1 < iVar2);
  return;
}

/* @k10d prime_resize_dma_read_lut_c_ch0 @ 0x10458e34
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_resize_dma_read_lut_c_ch0(PrimeResizeDmaDriver *self,uint16_t *table)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xf;
  iVar1 = 0;
  do {
    *(uint16_t *)(iVar1 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0200);
    *(uint16_t *)(iVar1 + 2 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0202);
    *(uint16_t *)(iVar1 + 4 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0204);
    *(uint16_t *)((uintptr_t)table + iVar1 + 6) = *(uint16_t *)(iVar1 + 0x400a0206);
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 8;
  } while (-1 < iVar2);
  return;
}

/* @k10d prime_resize_dma_read_lut_c_ch1 @ 0x10458e82
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_resize_dma_read_lut_c_ch1(PrimeResizeDmaDriver *self,uint16_t *table)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xf;
  iVar1 = 0;
  do {
    *(uint16_t *)(iVar1 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0400);
    *(uint16_t *)(iVar1 + 2 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0402);
    *(uint16_t *)(iVar1 + 4 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0404);
    *(uint16_t *)((uintptr_t)table + iVar1 + 6) = *(uint16_t *)(iVar1 + 0x400a0406);
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 8;
  } while (-1 < iVar2);
  return;
}

/* @k10d prime_resize_dma_read_lut_c_ch2 @ 0x10458ed0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_resize_dma_read_lut_c_ch2(PrimeResizeDmaDriver *self,uint16_t *table)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xf;
  iVar1 = 0;
  do {
    *(uint16_t *)(iVar1 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0600);
    *(uint16_t *)(iVar1 + 2 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0602);
    *(uint16_t *)(iVar1 + 4 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0604);
    *(uint16_t *)((uintptr_t)table + iVar1 + 6) = *(uint16_t *)(iVar1 + 0x400a0606);
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 8;
  } while (-1 < iVar2);
  return;
}

/* @k10d prime_resize_dma_read_lut_c_ch3 @ 0x10458f1e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Copies 16 bytes from MMIO region 0x400a0800 into a caller-provided buffer.
 * summary:
 *   The function performs a 16-iteration loop, each time reading four 16-bit words from
 *   consecutive addresses starting at 0x400a0800 and writing them to (uintptr_t)table. The source
 *   address 0x400a0800 is not listed in the Tier 1 memory map, so its specific peripheral
 *   role is unknown. No kernel calls or other functions are invoked.
 * @end */

void prime_resize_dma_read_lut_c_ch3(PrimeResizeDmaDriver *self,uint16_t *table)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0xf;
  iVar1 = 0;
  do {
    *(uint16_t *)(iVar1 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0800);
    *(uint16_t *)(iVar1 + 2 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0802);
    *(uint16_t *)(iVar1 + 4 + (uintptr_t)table) = *(uint16_t *)(iVar1 + 0x400a0804);
    *(uint16_t *)((uintptr_t)table + iVar1 + 6) = *(uint16_t *)(iVar1 + 0x400a0806);
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 8;
  } while (-1 < iVar2);
  return;
}
