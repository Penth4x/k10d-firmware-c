/* Target #108 Phase A: DmaChannelDriver (cls_105a0cd0) verbatim consolidation (32 -> 1).
 * 0x10441a78..0x10442711 (FR30 DMA Channel Driver) consolidated from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"
#include "dma_channel_driver.h"

/* @k10d dma_channel_driver_new @ 0x10441a78
 * name: verified (structural evidence: heap_alloc(0x34) when NULL; stores vtable 0x105a0cd0; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a0cd0 (vtable 0x105a0cd0, 0x34 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x34) when NULL; stores vtable 0x105a0cd0; returns param_1
 * @end */

/* WARNING: Struct "cls_105a0cd0": ignoring multiple overlapping fields */

DmaChannelDriver * dma_channel_driver_new(DmaChannelDriver *self,const DmaChannelInitCfg *cfg)

{
  if ((self != (DmaChannelDriver *)0x0) ||
     (self = (DmaChannelDriver *)heap_alloc((void *)sizeof(DmaChannelDriver)), self != (DmaChannelDriver *)0x0)) {
    irq_source_driver_base_new(&self->base);
    self->base.base.vtable = 0x105a0cd0/*ROM*/;
    self->base.irq_slot.vtable = 0x105a0d00/*ROM*/;
    self->reg_ctrl0      = (volatile uint16_t *)cfg->reg_ctrl0;
    self->reg_status     = (volatile uint16_t *)cfg->reg_status;
    self->reg_ctrl1      = (volatile uint16_t *)cfg->reg_ctrl1;
    self->reg_src_addr   = (volatile uint32_t *)cfg->reg_src_addr;
    self->reg_dst_addr   = (volatile uint32_t *)cfg->reg_dst_addr;
    self->reg_src_stride = (volatile uint32_t *)cfg->reg_src_stride;
    self->reg_dst_stride = (volatile uint32_t *)cfg->reg_dst_stride;
    self->reg_count      = (volatile uint32_t *)cfg->reg_count;
    self->reg_1c         = (volatile uint32_t *)cfg->reg_1c;
    irq_source_driver_base_bind_irq(&self->base,cfg->irq_vec);
    irq_source_driver_base_register_service(&self->base,cfg->service_id);
  }
  return self;
}

/* @k10d dma_channel_driver_delete @ 0x10441b1c
 * name: verified (structural evidence: stores vtable 0x105a0cd0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a0cd0 (vtable 0x105a0cd0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a0cd0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Struct "cls_105a0cd0": ignoring multiple overlapping fields */

void dma_channel_driver_delete(DmaChannelDriver *self,uint32_t flags)

{
  if (self != (DmaChannelDriver *)0x0) {
    self->base.base.vtable = 0x105a0cd0/*ROM*/;
    self->base.irq_slot.vtable = 0x105a0d00/*ROM*/;
    irq_source_driver_base_delete(&self->base,0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d dma_channel_driver_vslot2_ret1 @ 0x10441b5e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t dma_channel_driver_vslot2_ret1(void)

{
  return 1;
}

/* @k10d dma_channel_driver_vslot3_ret0 @ 0x10441b62
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t dma_channel_driver_vslot3_ret0(void)

{
  return 0;
}

/* @k10d dma_channel_driver_vslot_noop_10441b66 @ 0x10441b66
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_zero_stub_10441b62 0x10441b62)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t dma_channel_driver_vslot_noop_10441b66(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d dma_channel_driver_handle_irq @ 0x10441b68
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed call_virtual_slot_two_then_helper)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 on an object at param_1+8, then calls a helper on param_1,
 *   returning the virtual call's result.
 * summary:
 *   The function passes param_1+8 to irq_source_slot_dispatch, which is a verified virtual
 *   method slot 2 of class cls_1059e408, and stores its return value. It then calls
 *   clear_flag_in_object_field_10442118 with param_1 as the sole argument. The return value
 *   of the virtual call is returned to the caller. The role of
 *   clear_flag_in_object_field_10442118 is unknown from the provided information.
 * @end */

/* WARNING: Struct "cls_105a0cd0": ignoring multiple overlapping fields */

uint32_t dma_channel_driver_handle_irq(DmaChannelDriver *self,uint32_t arg)

{
  uint32_t uVar1;

  uVar1 = irq_source_slot_dispatch(&self->base.irq_slot,arg);
  dma_channel_ack_status(self);
  return uVar1;
}

/* @k10d dma_channel_memcpy_sync @ 0x10441b9c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x10441bbc) overlaps instruction at (ram,0x10441bba)
    */

uint32_t dma_channel_memcpy_sync(DmaChannelDriver *self,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  uint32_t stk_frame[14];   /* frame slots Ghidra left untyped (stack0xffffffc8..) */
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint32_t *puVar4;
  uint32_t *puVar5;
  uint32_t *puVar6;
  uint32_t *puVar7;
  uint32_t *puVar8;
  uint32_t *puVar9;
  uint32_t uVar10;
  
  puVar6 = (uint32_t *)((uint8_t *)stk_frame + 0x0);
  puVar5 = (uint32_t *)((uint8_t *)stk_frame + 0x0);
  puVar4 = (uint32_t *)((uint8_t *)stk_frame + 0x0);
  puVar8 = (uint32_t *)((uint8_t *)stk_frame + 0x0);
  puVar7 = (uint32_t *)((uint8_t *)stk_frame + 0x0);
  puVar9 = (uint32_t *)((uint8_t *)stk_frame + 0x0);
  if (((param_2 & 0x1f) == 0) && ((param_3 & 0x1f) == 0)) {
    if (param_4 < 0x20) {
      if (param_4 < 4) {
        if (param_4 < 2) {
          if (param_4 == 0) {
            return 0;
          }
          uVar10 = 0;
        }
        else {
          iVar1 = param_4 - (param_4 & 0xfffffffe);
          if (iVar1 != 0) {
            uVar2 = dma_channel_run_sync(self,param_2,param_3,param_4 & 0xfffffffe,1);
            *puVar6 = 0;
            uVar3 = dma_channel_run_sync(self,param_2,param_3,iVar1,*puVar6);
            if ((uVar2 & uVar3) == 0) {
              return 0;
            }
            return 1;
          }
          uVar10 = 1;
        }
      }
      else {
        iVar1 = param_4 - (param_4 & 0xfffffffc);
        if (iVar1 != 0) {
          uVar2 = dma_channel_run_sync(self,param_2,param_3,param_4 & 0xfffffffc,2);
          *puVar5 = 0;
          uVar3 = dma_channel_run_sync(self,param_2,param_3,iVar1,*puVar5);
          if ((uVar2 & uVar3) == 0) {
            return 0;
          }
          return 1;
        }
        uVar10 = 2;
      }
    }
    else {
      if (param_4 != (param_4 & 0xffffffe0)) {
        uVar2 = dma_channel_run_sync(self,param_2,param_3,param_4 & 0xffffffe0,5);
        *puVar4 = 0;
        uVar3 = dma_channel_run_sync(self,param_2,param_3,param_4 - (param_4 & 0xffffffe0),*puVar4);
        if ((uVar2 & uVar3) == 0) {
          return 0;
        }
        return 1;
      }
      uVar10 = 5;
    }
  }
  else if (((param_2 & 3) == 0) && ((param_3 & 3) == 0)) {
    if (param_4 < 4) {
      if (param_4 < 2) {
        if (param_4 == 0) {
          return 0;
        }
        uVar10 = 0;
      }
      else {
        iVar1 = param_4 - (param_4 & 0xfffffffe);
        if (iVar1 != 0) {
          uVar2 = dma_channel_run_sync(self,param_2,param_3,param_4 & 0xfffffffe,1);
          *puVar8 = 0;
          uVar3 = dma_channel_run_sync(self,param_2,param_3,iVar1,*puVar8);
          if ((uVar2 & uVar3) == 0) {
            return 0;
          }
          return 1;
        }
        uVar10 = 1;
      }
    }
    else {
      iVar1 = param_4 - (param_4 & 0xfffffffc);
      if (iVar1 != 0) {
        uVar2 = dma_channel_run_sync(self,param_2,param_3,param_4 & 0xfffffffc,2);
        *puVar7 = 0;
        uVar3 = dma_channel_run_sync(self,param_2,param_3,iVar1,*puVar7);
        if ((uVar2 & uVar3) == 0) {
          return 0;
        }
        return 1;
      }
      uVar10 = 2;
    }
  }
  else if (((param_2 & 1) == 0) && ((param_3 & 1) == 0)) {
    if (param_4 < 2) {
      if (param_4 == 0) {
        return 0;
      }
      uVar10 = 0;
    }
    else {
      iVar1 = param_4 - (param_4 & 0xfffffffe);
      if (iVar1 != 0) {
        uVar2 = dma_channel_run_sync(self,param_2,param_3,param_4 & 0xfffffffe,1);
        *puVar9 = 0;
        uVar3 = dma_channel_run_sync(self,param_2,param_3,iVar1,*puVar9);
        if ((uVar2 & uVar3) == 0) {
          return 0;
        }
        return 1;
      }
      uVar10 = 1;
    }
  }
  else {
    uVar10 = 0;
  }
  uVar10 = dma_channel_run_sync(self,param_2,param_3,param_4,uVar10);
  return uVar10;
}

/* @k10d dma_channel_start_async @ 0x10441df4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t dma_channel_start_async(DmaChannelDriver *self,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint8_t param_5)

{
  uint32_t uVar1;
  
  if (((param_4 == (param_4 & 0xffffffe0)) && ((param_2 & 0x1f) == 0)) && ((param_3 & 0x1f) == 0)) {
    uVar1 = 5;
  }
  else if (((param_4 == (param_4 & 0xfffffffc)) && ((param_2 & 3) == 0)) && ((param_3 & 3) == 0)) {
    uVar1 = 2;
  }
  else if (((param_4 != (param_4 & 0xfffffffe)) || ((param_2 & 1) != 0)) ||
          (uVar1 = 1, (param_3 & 1) != 0)) {
    uVar1 = 0;
  }
  dma_channel_reset_regs(self);
  dma_channel_set_ctrl0_low_nibble(self,0);
  dma_channel_set_ctrl0_bits_10_11(self,0x400);
  dma_channel_set_ctrl0_bits_4_6(self,0);
  dma_channel_set_ctrl1_src_width(self,uVar1);
  dma_channel_set_ctrl1_dst_width(self,uVar1);
  dma_channel_set_ctrl1_src_mode(self,8);
  dma_channel_set_ctrl1_dst_mode(self,8);
  dma_channel_set_ctrl0_bits_8_9(self,0);
  dma_channel_set_src_addr(self,param_2);
  dma_channel_set_dst_addr(self,param_3);
  dma_channel_set_src_stride(self,0);
  dma_channel_set_dst_stride(self,0);
  dma_channel_set_count(self,param_4);
  dma_channel_set_reg_1c(self,0);
  dma_channel_set_ctrl1_irq_en(self,param_5);
  dma_channel_start_trigger(self);
  return 1;
}

/* @k10d dma_channel_reset_regs @ 0x10441ec4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_reset_regs(DmaChannelDriver *self)

{
  *self->reg_ctrl0 = *self->reg_ctrl0 & 0xf080;
  *self->reg_status = *self->reg_status & 0x80;
  dma_channel_set_ctrl1_bit11(self,1);
  *self->reg_ctrl1 = *self->reg_ctrl1 & 0x400;
  *self->reg_src_addr = 0;
  *self->reg_dst_addr = 0;
  *self->reg_src_stride = 0;
  *self->reg_dst_stride = 0;
  *self->reg_count = 0;
  *self->reg_1c = 0;
  return;
}

/* @k10d dma_channel_set_ctrl0_bits_10_11 @ 0x10441f2a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_set_ctrl0_bits_10_11(DmaChannelDriver *self,uint16_t param_2)

{
  *self->reg_ctrl0 = *self->reg_ctrl0 & 0xf3ff | param_2 & 0xc00;
  return;
}

/* @k10d dma_channel_set_ctrl0_bits_8_9 @ 0x10441f46
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_set_ctrl0_bits_8_9(DmaChannelDriver *self,uint16_t param_2)

{
  *self->reg_ctrl0 = *self->reg_ctrl0 & 0xfcff | param_2 & 0x300;
  return;
}

/* @k10d dma_channel_set_ctrl0_bits_4_6 @ 0x10441f62
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_set_ctrl0_bits_4_6(DmaChannelDriver *self,uint16_t param_2)

{
  *self->reg_ctrl0 = *self->reg_ctrl0 & 0xff8f | param_2 & 0x70;
  return;
}

/* @k10d dma_channel_set_ctrl0_low_nibble @ 0x10441f7a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_set_ctrl0_low_nibble(DmaChannelDriver *self,uint16_t param_2)

{
  *self->reg_ctrl0 = *self->reg_ctrl0 & 0xfff0 | param_2 & 0xf;
  return;
}

/* @k10d dma_channel_start_trigger @ 0x10441f92
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_start_trigger(DmaChannelDriver *self)

{
  *self->reg_ctrl1 = *self->reg_ctrl1 & 0x7fff | 0x8000;
  return;
}

/* @k10d dma_channel_set_ctrl1_irq_en @ 0x10441faa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_set_ctrl1_irq_en(DmaChannelDriver *self,int32_t param_2)

{
  ushort uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 0x4000;
  }
  *self->reg_ctrl1 = *self->reg_ctrl1 & 0xbfff | uVar1;
  return;
}

/* @k10d dma_channel_set_ctrl1_bit11 @ 0x10442028
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_set_ctrl1_bit11(DmaChannelDriver *self,int32_t param_2)

{
  ushort uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 0x800;
  }
  *self->reg_ctrl1 = *self->reg_ctrl1 & 0xf7ff | uVar1;
  return;
}

/* @k10d dma_channel_set_ctrl1_src_mode @ 0x10442052
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_set_ctrl1_src_mode(DmaChannelDriver *self,uint16_t param_2)

{
  *self->reg_ctrl1 = *self->reg_ctrl1 & 0xfcff | (param_2 & 0x18) << 5;
  return;
}

/* @k10d dma_channel_set_ctrl1_src_width @ 0x10442072
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_set_ctrl1_src_width(DmaChannelDriver *self,uint16_t param_2)

{
  *self->reg_ctrl1 = *self->reg_ctrl1 & 0xff1f | (param_2 & 7) << 5;
  return;
}

/* @k10d dma_channel_set_ctrl1_dst_mode @ 0x10442090
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_set_ctrl1_dst_mode(DmaChannelDriver *self,uint16_t param_2)

{
  *self->reg_ctrl1 = *self->reg_ctrl1 & 0xffe7 | param_2 & 0x18;
  return;
}

/* @k10d dma_channel_set_ctrl1_dst_width @ 0x104420a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_set_ctrl1_dst_width(DmaChannelDriver *self,uint16_t param_2)

{
  *self->reg_ctrl1 = *self->reg_ctrl1 & 0xfff8 | param_2 & 7;
  return;
}

/* @k10d dma_channel_set_src_addr @ 0x104420c0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_set_src_addr(DmaChannelDriver *self,uint32_t param_2)

{
  *self->reg_src_addr = param_2;
  return;
}

/* @k10d dma_channel_set_dst_addr @ 0x104420c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_set_dst_addr(DmaChannelDriver *self,uint32_t param_2)

{
  *self->reg_dst_addr = param_2;
  return;
}

/* @k10d dma_channel_set_src_stride @ 0x104420d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_set_src_stride(DmaChannelDriver *self,uint32_t param_2)

{
  *self->reg_src_stride = param_2;
  return;
}

/* @k10d dma_channel_set_dst_stride @ 0x104420d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_set_dst_stride(DmaChannelDriver *self,uint32_t param_2)

{
  *self->reg_dst_stride = param_2;
  return;
}

/* @k10d dma_channel_set_count @ 0x104420e0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_set_count(DmaChannelDriver *self,uint32_t param_2)

{
  *self->reg_count = param_2;
  return;
}

/* @k10d dma_channel_set_reg_1c @ 0x104420e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_set_reg_1c(DmaChannelDriver *self,uint32_t param_2)

{
  *self->reg_1c = param_2;
  return;
}

/* @k10d dma_channel_is_busy @ 0x104420f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool dma_channel_is_busy(DmaChannelDriver *self)

{
  return (*self->reg_status & 0x8000) != 0;
}

/* @k10d dma_channel_ack_status @ 0x10442118
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears all bits except bit 7 of the 16-bit field at offset 0x14 in the object pointed
 *   to by param_1.
 * summary:
 *   The function reads a 16-bit value from offset 0x14 of the structure passed in param_1,
 *   masks it with 0x80, and writes the result back. This operation preserves only bit 7
 *   (value 0x80) and clears bits 0-6 and 8-15 of that field. No other memory locations are
 *   accessed and no functions are called.
 * @end */

void dma_channel_ack_status(DmaChannelDriver *self)

{
  *self->reg_status = *self->reg_status & 0x80;
  return;
}

/* @k10d dma_channel_is_done @ 0x1044218e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool dma_channel_is_done(DmaChannelDriver *self)

{
  return (*self->reg_status & 0x100) != 0;
}

/* @k10d dma_channel_run_sync @ 0x104421b0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Configures a device via a series of register writes and waits for a status flag to
 *   clear.
 * summary:
 *   The function calls a sequence of 18 helper functions, passing param_1 as the first
 *   argument to all of them. Several callees receive specific constants (0, 0x400, 8) or
 *   the other parameters (param_2 through param_5). After the configuration sequence, it
 *   enters a loop calling test_bit15_of_vtable_slot until it returns 0. Finally, it calls
 *   test_bit_8_of_vtable_slot and returns its result. The pattern suggests initializing a
 *   peripheral or subsystem and waiting for it to be ready.
 * @end */

uint32_t dma_channel_run_sync(DmaChannelDriver *self,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5)

{
  int iVar1;
  uint32_t uVar2;
  
  /* B-3c FIX (d329): r4 (param slot 0) IS param_1; line 48 calls dma_channel_reset_regs(self)
   * on the same object. The decompiler dropped the arg to __frv_reg_unset(4) (stub->0). Masked at
   * runtime only because r4 still holds param_1 at this first statement; substitute the real param. */
  dma_channel_reset_regs(self);
  dma_channel_set_ctrl0_low_nibble(self,0);
  dma_channel_set_ctrl0_bits_10_11(self,0x400);
  dma_channel_set_ctrl0_bits_4_6(self,0);
  dma_channel_set_ctrl1_src_width(self,param_5);
  dma_channel_set_ctrl1_dst_width(self,param_5);
  dma_channel_set_ctrl1_src_mode(self,8);
  dma_channel_set_ctrl1_dst_mode(self,8);
  dma_channel_set_ctrl0_bits_8_9(self,0);
  dma_channel_set_src_addr(self,param_2);
  dma_channel_set_dst_addr(self,param_3);
  dma_channel_set_src_stride(self,0);
  dma_channel_set_dst_stride(self,0);
  dma_channel_set_count(self,param_4);
  dma_channel_set_reg_1c(self,0);
  dma_channel_start_trigger(self);
  iVar1 = dma_channel_is_busy(self);
  while (iVar1 != 0) {
    iVar1 = dma_channel_is_busy(self);
  }
  uVar2 = dma_channel_is_done(self);
  dma_channel_reset_regs(self);
  return uVar2;
}

/* @k10d dma_channel_init_cfg_new @ 0x1044223e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_init_cfg_new(DmaChannelInitCfg *cfg)

{
  if ((cfg != (DmaChannelInitCfg *)0x0) ||
     (cfg = (DmaChannelInitCfg *)heap_alloc((void *)sizeof(DmaChannelInitCfg)), cfg != (DmaChannelInitCfg *)0x0)) {
    cfg->reg_ctrl0 = 0;
    cfg->reg_status = 0;
    cfg->reg_ctrl1 = 0;
    cfg->reg_src_addr = 0;
    cfg->reg_dst_addr = 0;
    cfg->reg_src_stride = 0;
    cfg->reg_dst_stride = 0;
    cfg->reg_count = 0;
    cfg->reg_1c = 0;
    cfg->service_id = 0;
    cfg->irq_vec = 0;
  }
  return;
}

/* @k10d dma_channel_init_cfg_delete @ 0x10442282
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void dma_channel_init_cfg_delete(DmaChannelInitCfg *cfg,uint32_t flags)

{
  if ((cfg != (DmaChannelInitCfg *)0x0) && ((flags & 1) != 0)) {
    heap_free((void *)cfg);
  }
  return;
}

