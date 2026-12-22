#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"
#include "prime_isp_sub_28b4_driver.h"

/* @k10d prime_isp_sub28b4_new @ 0x10457782
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105a28b4; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a28b4 (vtable 0x105a28b4, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105a28b4; returns param_1
 * @end */

PrimeIspSub28b4Driver * prime_isp_sub28b4_new(PrimeIspSub28b4Driver *self)

{
  if ((self != (PrimeIspSub28b4Driver *)0x0) ||
     (self = (PrimeIspSub28b4Driver *)heap_alloc((void *)sizeof(PrimeIspSub28b4Driver)), self != (PrimeIspSub28b4Driver *)0x0)) {
    irq_source_driver_base_new(&self->base);
    self->base.base.vtable = 0x105a28b4/*ROM*/;
    self->base.irq_slot.vtable = 0x105a28e4/*ROM*/;
    self->regs = 0;
  }
  return self;
}

/* @k10d prime_isp_sub28b4_delete @ 0x104577c8
 * name: verified (structural evidence: stores vtable 0x105a28b4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a28b4 (vtable 0x105a28b4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a28b4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void prime_isp_sub28b4_delete(PrimeIspSub28b4Driver *self,uint32_t flags)

{
  if (self != (PrimeIspSub28b4Driver *)0x0) {
    self->base.base.vtable = 0x105a28b4/*ROM*/;
    self->base.irq_slot.vtable = 0x105a28e4/*ROM*/;
    irq_source_driver_base_delete(&self->base,0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d prime_isp_sub28b4_vslot2_ret1 @ 0x1045780a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

uint32_t prime_isp_sub28b4_vslot2_ret1(void)

{
  return 1;
}

/* @k10d prime_isp_sub28b4_vslot3_stop_if_running @ 0x1045780e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Calls a predicate on the object and, if true, invokes a reset helper with argument 0.
 * summary:
 *   This is virtual method slot 3 of class cls_105a28b4. It calls
 *   test_flag_bit_15_of_field(param_1) to obtain a boolean condition. If the condition is
 *   true, it calls set_flag_bit_in_word_at_offset_0x10(param_1, 0). It always returns 1.
 *   The specific roles of the callees are not yet determined, so the behavior is described
 *   mechanically as a conditional reset or state change.
 * @end */

uint32_t prime_isp_sub28b4_vslot3_stop_if_running(PrimeIspSub28b4Driver *self)

{
  bool bVar1;

  bVar1 = prime_isp_sub28b4_is_running(self);
  if (bVar1) {
    prime_isp_sub28b4_set_run(self,0);
  }
  return 1;
}

/* @k10d prime_isp_sub28b4_vslot_noop_10457828 @ 0x10457828
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after virtual_slot3_check_and_reset 0x1045780e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t prime_isp_sub28b4_vslot_noop_10457828(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d prime_isp_sub28b4_handle_irq @ 0x1045782a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 2 of the object at offset 8 of the given pointer.
 * summary:
 *   Takes a pointer in param_1, adds 8 to reach a member object, and calls its virtual
 *   method slot 2 (cls_1059e408). No other side effects are visible in this wrapper.
 * @end */

void prime_isp_sub28b4_handle_irq(PrimeIspSub28b4Driver *self,uint32_t arg)

{
  irq_source_slot_dispatch(&self->base.irq_slot,arg);
  return;
}

/* @k10d prime_isp_sub28b4_set_run @ 0x1045783a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_isp_sub28b4_set_run(PrimeIspSub28b4Driver *self,int32_t param_2)

{
  ushort uVar1;
  
  uVar1 = *(uint16_t *)(self->regs) & 0xef;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x8000;
  }
  *(uint16_t *)(self->regs) = uVar1;
  return;
}

/* @k10d prime_isp_sub28b4_is_running @ 0x10457860
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns true if bit 15 of the 16-bit field at offset 0x10 of the object is set.
 * summary:
 *   Reads a 16-bit value from offset 0x10 of the object pointed to by param_1 and tests bit
 *   15 (mask 0x8000). It is a virtual method (slot 3) of class cls_105a28b4, called from
 *   virtual_slot3_check_and_reset. No callees are present; the role of the specific flag is
 *   not determinable from the code alone.
 * @end */

bool prime_isp_sub28b4_is_running(PrimeIspSub28b4Driver *self)

{
  return (*(uint16_t *)(self->regs) & 0x8000) != 0;
}

/* @k10d prime_isp_sub28b4_set_mode_bits @ 0x10457874
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Sets specific bits in a 16-bit field at offset 0x10 of an object while preserving other
 *   bits.
 * summary:
 *   The function performs a read-modify-write on the 16-bit value at param_1 + 0x10. It
 *   masks the existing value with 0x8028 to clear bits 0, 1, 2, 3, 5, and 15, then ORs in
 *   param_2 to set the new state. It is part of the rtos_wrappers_and_heap module and is
 *   called by configure_sensor_readout_params_10505030. No kernel calls or device I/O are
 *   performed.
 * @end */

void prime_isp_sub28b4_set_mode_bits(PrimeIspSub28b4Driver *self,uint16_t param_2)

{
  *(uint16_t *)(self->regs) = *(uint16_t *)(self->regs) & 0x8028 | param_2;
  return;
}

/* @k10d prime_isp_sub28b4_set_ctrl_bit5 @ 0x1045789e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_isp_sub28b4_set_ctrl_bit5(PrimeIspSub28b4Driver *self,int32_t param_2)

{
  ushort uVar1;
  
  uVar1 = *(uint16_t *)(self->regs) & 0x80cf;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x20;
  }
  *(uint16_t *)(self->regs) = uVar1;
  return;
}

/* @k10d prime_isp_sub28b4_set_ctrl_bit3 @ 0x104578d6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_isp_sub28b4_set_ctrl_bit3(PrimeIspSub28b4Driver *self,int32_t param_2)

{
  ushort uVar1;
  
  uVar1 = *(uint16_t *)(self->regs) & 32999;
  if (param_2 != 0) {
    uVar1 = uVar1 | 8;
  }
  *(uint16_t *)(self->regs) = uVar1;
  return;
}

/* @k10d prime_isp_sub28b4_set_reg_02 @ 0x1045790e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes the lower 9 bits of param_2 into a ushort field at offset 2 of a sub-object
 *   pointed to by param_1+0x10.
 * summary:
 *   The function dereferences the pointer stored at param_1+0x10 and writes (param_2 &
 *   0x1ff) to the ushort at offset 2 of that sub-object. It has no callees and performs a
 *   single masked store. The role of the object and field is not determinable from the
 *   pseudocode alone.
 * @end */

void prime_isp_sub28b4_set_reg_02(PrimeIspSub28b4Driver *self,uint16_t param_2)

{
  *(ushort *)(self->regs + 2) = param_2 & 0x1ff;
  return;
}

/* @k10d prime_isp_sub28b4_set_reg_04 @ 0x10457930
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_isp_sub28b4_set_reg_04(PrimeIspSub28b4Driver *self,uint16_t param_2)

{
  *(ushort *)(self->regs + 4) = param_2 & 0xfff;
  return;
}

/* @k10d prime_isp_sub28b4_set_reg_06 @ 0x10457952
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_isp_sub28b4_set_reg_06(PrimeIspSub28b4Driver *self,uint16_t param_2)

{
  *(ushort *)(self->regs + 6) = param_2 & 0xfff;
  return;
}

/* @k10d prime_isp_sub28b4_set_reg_08 @ 0x10457974
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_isp_sub28b4_set_reg_08(PrimeIspSub28b4Driver *self,uint16_t param_2)

{
  *(ushort *)(self->regs + 8) = param_2 & 0x1fff;
  return;
}

/* @k10d prime_isp_sub28b4_set_reg_0a @ 0x10457996
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Stores the lower 12 bits of param_2 into a ushort field at offset 10 of a sub-object
 *   pointed to by a pointer at offset 0x10 of param_1.
 * summary:
 *   The function dereferences param_1 + 0x10 to get a base pointer, then writes (param_2 &
 *   0xfff) to offset 10 of that structure. It is a simple setter with no kernel calls or
 *   other side effects. The specific role of the object and field is not determinable from
 *   the pseudocode alone.
 * @end */

void prime_isp_sub28b4_set_reg_0a(PrimeIspSub28b4Driver *self,uint16_t param_2)

{
  *(ushort *)(self->regs + 10) = param_2 & 0xfff;
  return;
}

/* @k10d prime_isp_sub28b4_set_reg_0c @ 0x104579b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_isp_sub28b4_set_reg_0c(PrimeIspSub28b4Driver *self,uint16_t param_2)

{
  *(ushort *)(self->regs + 0xc) = param_2 & 0xfff;
  return;
}

/* @k10d prime_isp_sub28b4_set_ch0_mode_16 @ 0x104579da
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit field at offset 0x16 of an object, masks it with 0x777, inserts param_3
 *   into bits 12-13, and sets bit 14 if param_2 is non-zero.
 * summary:
 *   The function performs an atomic-style read-modify-write on a 16-bit status or control
 *   word located at *(param_1 + 0x10) + 0x16. It preserves bits 0-9 and 11 (mask 0x777),
 *   overwrites bits 12-13 with the lower two bits of param_3, and conditionally sets bit 14
 *   (0x4000) based on param_2. No kernel calls or MMIO writes are visible, indicating this
 *   is a pure memory manipulation routine likely used to update state flags within a task
 *   or object control block.
 * @end */

void prime_isp_sub28b4_set_ch0_mode_16(PrimeIspSub28b4Driver *self,int32_t param_2,uint16_t param_3)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)(self->regs + 0x16) & 0x777 | (param_3 & 3) << 0xc;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x4000;
  }
  *(ushort *)(self->regs + 0x16) = uVar1;
  return;
}

/* @k10d prime_isp_sub28b4_set_ch1_mode_16 @ 0x10457a18
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit field at offset 0x16 of a sub-object, masks it with 0x7077, inserts the
 *   low 2 bits of param_3 into bits 8-9, and optionally sets bit 10.
 * summary:
 *   The function treats param_1 as a pointer to a structure containing a pointer at offset
 *   0x10. It dereferences that pointer and accesses a 16-bit value at offset 0x16. It
 *   preserves specific bits (0x7077) while replacing bits 8-9 with the lower 2 bits of
 *   param_3. If param_2 is non-zero, it sets bit 10 (0x400). The result is written back to
 *   the same location. No kernel calls or MMIO writes are visible in the pseudocode,
 *   despite the module context suggesting RTOS wrappers.
 * @end */

void prime_isp_sub28b4_set_ch1_mode_16(PrimeIspSub28b4Driver *self,int32_t param_2,uint16_t param_3)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)(self->regs + 0x16) & 0x7077 | (param_3 & 3) << 8;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x400;
  }
  *(ushort *)(self->regs + 0x16) = uVar1;
  return;
}

/* @k10d prime_isp_sub28b4_set_ch2_mode_16 @ 0x10457a56
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit field at offset 0x16 of a sub-object, masks it with 0x7707, inserts the
 *   low 2 bits of param_3 into bits 4-5, and sets bit 6 if param_2 is non-zero.
 * summary:
 *   The function performs a read-modify-write on a 16-bit value located at *(param_1 +
 *   0x10) + 0x16. It preserves bits defined by the mask 0x7707, overwrites bits 4 and 5
 *   with the lower two bits of param_3, and conditionally sets bit 6 based on param_2. No
 *   kernel calls or MMIO writes are observed, indicating this is a pure in-memory state
 *   update, likely for a task or object control block within the RTOS wrapper module.
 * @end */

void prime_isp_sub28b4_set_ch2_mode_16(PrimeIspSub28b4Driver *self,int32_t param_2,uint16_t param_3)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)(self->regs + 0x16) & 0x7707 | (param_3 & 3) << 4;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x40;
  }
  *(ushort *)(self->regs + 0x16) = uVar1;
  return;
}

/* @k10d prime_isp_sub28b4_set_ch3_mode_16 @ 0x10457a90
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit field at offset 0x16 of a sub-object, masks it with 0x7770, ORs in the
 *   low 2 bits of param_3 and bit 2 if param_2 is non-zero, then writes the result back.
 * summary:
 *   The function performs a read-modify-write on a ushort located at *(param_1 + 0x10) +
 *   0x16. It preserves bits 4-14 (mask 0x7770), replaces bits 0-1 with the lower two bits
 *   of param_3, and sets bit 2 (value 4) if param_2 is non-zero. No kernel calls or MMIO
 *   writes are observed, indicating this is a pure in-memory state update on a data
 *   structure.
 * @end */

void prime_isp_sub28b4_set_ch3_mode_16(PrimeIspSub28b4Driver *self,int32_t param_2,uint16_t param_3)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)(self->regs + 0x16) & 0x7770 | param_3 & 3;
  if (param_2 != 0) {
    uVar1 = uVar1 | 4;
  }
  *(ushort *)(self->regs + 0x16) = uVar1;
  return;
}

/* @k10d prime_isp_sub28b4_set_reg_20 @ 0x10457b66
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_isp_sub28b4_set_reg_20(PrimeIspSub28b4Driver *self,uint16_t param_2)

{
  *(ushort *)(self->regs + 0x20) = param_2 & 0xff;
  return;
}

/* @k10d prime_isp_sub28b4_set_reg_22 @ 0x10457b80
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_isp_sub28b4_set_reg_22(PrimeIspSub28b4Driver *self,uint16_t param_2)

{
  *(ushort *)(self->regs + 0x22) = param_2 & 0xff;
  return;
}

/* @k10d prime_isp_sub28b4_set_reg_24 @ 0x10457b9a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_isp_sub28b4_set_reg_24(PrimeIspSub28b4Driver *self,uint16_t param_2)

{
  *(ushort *)(self->regs + 0x24) = param_2 & 0xff;
  return;
}

/* @k10d prime_isp_sub28b4_set_reg_26 @ 0x10457bb4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_isp_sub28b4_set_reg_26(PrimeIspSub28b4Driver *self,uint16_t param_2)

{
  *(ushort *)(self->regs + 0x26) = param_2 & 0xff;
  return;
}

/* @k10d prime_isp_sub28b4_set_reg_28 @ 0x10457bce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_isp_sub28b4_set_reg_28(PrimeIspSub28b4Driver *self,uint16_t param_2)

{
  *(ushort *)(self->regs + 0x28) = param_2 & 0xf;
  return;
}

/* @k10d prime_isp_sub28b4_set_pair_30 @ 0x10457bec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_isp_sub28b4_set_pair_30(PrimeIspSub28b4Driver *self,uint16_t param_2,uint16_t param_3)

{
  *(ushort *)(self->regs + 0x30) = param_2 & 0xff;
  *(ushort *)(self->regs + 0x32) = param_3 & 0xff;
  return;
}

/* @k10d prime_isp_sub28b4_set_pair_34 @ 0x10457c1c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_isp_sub28b4_set_pair_34(PrimeIspSub28b4Driver *self,uint16_t param_2,uint16_t param_3)

{
  *(ushort *)(self->regs + 0x34) = param_2 & 0x3f;
  *(ushort *)(self->regs + 0x36) = param_3 & 0x3f;
  return;
}

/* @k10d prime_isp_sub28b4_set_matrix_16 @ 0x10457c50
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_isp_sub28b4_set_matrix_16(PrimeIspSub28b4Driver *self,const uint16_t *param_2)

{
  *(ushort *)(self->regs + 0x38) = *param_2 & 0x3ff;
  *(ushort *)(self->regs + 0x3a) = param_2[1] & 0x3ff;
  *(ushort *)(self->regs + 0x3c) = param_2[2] & 0x3ff;
  *(ushort *)(self->regs + 0x3e) = param_2[3] & 0x3ff;
  *(ushort *)(self->regs + 0x40) = param_2[4] & 0x3ff;
  *(ushort *)(self->regs + 0x42) = param_2[5] & 0x3ff;
  *(ushort *)(self->regs + 0x44) = param_2[6] & 0x3ff;
  *(ushort *)(self->regs + 0x46) = param_2[7] & 0x3ff;
  *(ushort *)(self->regs + 0x48) = param_2[8] & 0x3ff;
  *(ushort *)(self->regs + 0x4a) = param_2[9] & 0x3ff;
  *(ushort *)(self->regs + 0x4c) = param_2[10] & 0x3ff;
  *(ushort *)(self->regs + 0x4e) = param_2[0xb] & 0x3ff;
  *(ushort *)(self->regs + 0x50) = param_2[0xc] & 0x3ff;
  *(ushort *)(self->regs + 0x52) = param_2[0xd] & 0x3ff;
  *(ushort *)(self->regs + 0x54) = param_2[0xe] & 0x3ff;
  *(ushort *)(self->regs + 0x56) = param_2[0xf] & 0x3ff;
  return;
}

/* @k10d prime_isp_sub28b4_set_matrix_12 @ 0x10457d32
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_isp_sub28b4_set_matrix_12(PrimeIspSub28b4Driver *self,const uint16_t *param_2)

{
  *(ushort *)(self->regs + 0x38) = *param_2 & 0x3ff;
  *(ushort *)(self->regs + 0x3a) = param_2[1] & 0x3ff;
  *(ushort *)(self->regs + 0x3c) = param_2[2] & 0x3ff;
  *(ushort *)(self->regs + 0x3e) = param_2[3] & 0x3ff;
  *(ushort *)(self->regs + 0x40) = param_2[4] & 0x3ff;
  *(ushort *)(self->regs + 0x42) = param_2[5] & 0x3ff;
  *(ushort *)(self->regs + 0x44) = param_2[6] & 0x3ff;
  *(ushort *)(self->regs + 0x46) = param_2[7] & 0x3ff;
  *(ushort *)(self->regs + 0x48) = param_2[8] & 0x3ff;
  *(ushort *)(self->regs + 0x4a) = param_2[9] & 0x3ff;
  *(ushort *)(self->regs + 0x4c) = param_2[10] & 0x3ff;
  *(ushort *)(self->regs + 0x4e) = param_2[0xb] & 0x3ff;
  *(uint16_t *)(self->regs + 0x50) = 0;
  *(uint16_t *)(self->regs + 0x52) = 0;
  *(uint16_t *)(self->regs + 0x54) = 0;
  *(uint16_t *)(self->regs + 0x56) = 0;
  return;
}

/* @k10d prime_isp_sub28b4_set_matrix_9 @ 0x10457dfe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void prime_isp_sub28b4_set_matrix_9(PrimeIspSub28b4Driver *self,const uint16_t *param_2)

{
  *(ushort *)(self->regs + 0x38) = *param_2 & 0x3ff;
  *(ushort *)(self->regs + 0x3a) = param_2[1] & 0x3ff;
  *(ushort *)(self->regs + 0x3c) = param_2[2] & 0x3ff;
  *(uint16_t *)(self->regs + 0x3e) = 0;
  *(ushort *)(self->regs + 0x40) = param_2[3] & 0x3ff;
  *(ushort *)(self->regs + 0x42) = param_2[4] & 0x3ff;
  *(ushort *)(self->regs + 0x44) = param_2[5] & 0x3ff;
  *(uint16_t *)(self->regs + 0x46) = 0;
  *(ushort *)(self->regs + 0x48) = param_2[6] & 0x3ff;
  *(ushort *)(self->regs + 0x4a) = param_2[7] & 0x3ff;
  *(ushort *)(self->regs + 0x4c) = param_2[8] & 0x3ff;
  *(uint16_t *)(self->regs + 0x4e) = 0;
  *(uint16_t *)(self->regs + 0x50) = 0;
  *(uint16_t *)(self->regs + 0x52) = 0;
  *(uint16_t *)(self->regs + 0x54) = 0;
  *(uint16_t *)(self->regs + 0x56) = 0;
  return;
}

/* @k10d prime_isp_sub28b4_set_reg_58 @ 0x104580c6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Writes the low byte of param_2 to offset 0x58 of a sub-object pointed to by the field
 *   at offset 0x10 of param_1.
 * summary:
 *   The function dereferences the pointer stored at param_1 + 0x10 and writes the lower 8
 *   bits of param_2 to offset 0x58 of that sub-object. It is a simple pointer-indirect
 *   store with no other side effects or kernel calls. The role of the sub-object and the
 *   specific field at 0x58 cannot be determined from the pseudocode alone.
 * @end */

void prime_isp_sub28b4_set_reg_58(PrimeIspSub28b4Driver *self,uint16_t param_2)

{
  *(ushort *)(self->regs + 0x58) = param_2 & 0xff;
  return;
}

/* @k10d prime_isp_sub28b4_lut_addr_400 @ 0x10458120
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns the value at offset 0x10 of the given structure plus 0x400.
 * summary:
 *   A trivial accessor that reads a 32-bit field at offset 0x10 from the object pointed to
 *   by param_1 and adds the constant 0x400 to it. It has no callees and performs no side
 *   effects. The specific role of the field or the meaning of the 0x400 offset is not
 *   determinable from the pseudocode alone.
 * @end */

uintptr_t prime_isp_sub28b4_lut_addr_400(PrimeIspSub28b4Driver *self)

{
  return self->regs + 0x400;
}

/* @k10d prime_isp_sub28b4_lut_addr_500 @ 0x1045812c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns the size of a heap-allocated block by reading the size field at offset 0x10 and
 *   adding the 0x500-byte header overhead.
 * summary:
 *   The function takes a pointer to a heap block header (param_1), reads the integer at
 *   offset 0x10, and adds 0x500 to it. This pattern is consistent with retrieving the user-
 *   visible size of a heap allocation where the allocator stores the payload size at a
 *   fixed offset and the total block size includes a 0x500-byte header/metadata region. It
 *   is a pure accessor with no side effects.
 * @end */

uintptr_t prime_isp_sub28b4_lut_addr_500(PrimeIspSub28b4Driver *self)

{
  return self->regs + 0x500;
}

/* @k10d prime_isp_sub28b4_lut_addr_600 @ 0x10458138
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns the value stored at offset 0x10 of the given object pointer plus 0x600.
 * summary:
 *   The function takes a single pointer argument, reads the 32-bit integer located at
 *   offset 0x10 within that structure, and adds the constant 0x600 to it before returning
 *   the result. It has no callees and performs no side effects. The specific role of the
 *   object or the meaning of the 0x600 offset is not determinable from the provided
 *   context.
 * @end */

uintptr_t prime_isp_sub28b4_lut_addr_600(PrimeIspSub28b4Driver *self)

{
  return self->regs + 0x600;
}

/* @k10d prime_isp_sub28b4_lut_addr_700 @ 0x10458144
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns the value stored at offset 0x10 of the object pointed to by param_1.
 * summary:
 *   A one-line accessor that dereferences param_1 + 0x10 and returns the 32-bit integer
 *   found there. No side effects, no callees, and no camera-specific behavior is evident
 *   from the code alone.
 * @end */

uintptr_t prime_isp_sub28b4_lut_addr_700(PrimeIspSub28b4Driver *self)

{
  return self->regs + 0x700;
}
