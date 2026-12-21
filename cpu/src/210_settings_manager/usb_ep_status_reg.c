#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_reg_bitfield.h"
#include "usb_ep_status_reg.h"

/* @k10d cls_105b719c_new @ 0x104aac3a
 * name: verified (structural evidence: heap_alloc(0x48) when NULL; stores vtable 0x105b719c; returns param_1)
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b719c (vtable 0x105b719c, 0x48 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x48) when NULL; stores vtable 0x105b719c; returns param_1
 * @end */
UsbEpStatusReg * usb_ep_status_reg_new(UsbEpStatusReg *self,int param_2)

{
  uint uVar1;
  void *pvVar2;
  int iVar3;
  int iVar4;
  uint8_t *puVar5;
  uint *puVar6;
  uint8_t auStack_14 [4];
  
  puVar5 = auStack_14;
  puVar6 = (uint *)auStack_14;
  if ((self != (UsbEpStatusReg *)0x0) ||
     (self = (UsbEpStatusReg *)heap_alloc((void *)0x48), puVar6 = (uint *)puVar5,
     self != (UsbEpStatusReg *)0x0)) {
    iVar3 = param_2 * 4;
    pvVar2 = *(void **)(DAT_800490cc/*SDRAM*/ + iVar3);
    iVar4 = *(int *)(iVar3 + -0x7ffef9dc);
    uVar1 = *(uint *)(iVar4 + 0xc) | *(uint *)(iVar4 + 8) | *(uint *)(iVar4 + 0x10) |
            *(uint *)(iVar4 + 0x14) | *(uint *)(iVar4 + 0x18) | *(uint *)(iVar4 + 0x1c) |
            *(uint *)(iVar4 + 0x20) | *(uint *)(iVar4 + 0x24) | *(uint *)(iVar4 + 0x28) |
            *(uint *)(iVar4 + 0x2c);
    *puVar6 = uVar1;
    usb_reg_bitfield_new((UsbRegBitfield *)(uintptr_t)(&self->base),pvVar2,0,uVar1,*puVar6);
    self->base.field_0x10 = 0x105b719c/*ROM*/;
    self->status_masks[0] = **(uint32_t **)(iVar3 + -0x7ffef9dc);
    self->status_masks[1] = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 4);
    self->status_masks[2] = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 8);
    self->status_masks[3] = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 0xc);
    self->status_masks[4] = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 0x10);
    self->status_masks[5] = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 0x14);
    self->status_masks[6] = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 0x18);
    self->status_masks[7] = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 0x1c);
    self->status_masks[8] = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 0x20);
    self->status_masks[9] = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 0x24);
    self->status_masks[10] = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 0x28);
    self->status_masks[11] = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 0x2c);
    iVar3 = *(int *)(iVar3 + -0x7ffef9dc);
    self->combined_mask =
         *(uint *)(iVar3 + 0xc) | *(uint *)(iVar3 + 0x10) | *(uint *)(iVar3 + 0x14) |
         *(uint *)(iVar3 + 0x18) | *(uint *)(iVar3 + 0x1c) | *(uint *)(iVar3 + 0x20) |
         *(uint *)(iVar3 + 0x24) | *(uint *)(iVar3 + 0x28);
  }
  return self;
}

/* @k10d cls_105b719c_delete @ 0x104aad94
 * name: verified (structural evidence: stores vtable 0x105b719c to *this; heap_free(this) under (param_2 & 1))
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b719c (vtable 0x105b719c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b719c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_ep_status_reg_delete(UsbEpStatusReg *self,uint param_2)

{
  if (self != (UsbEpStatusReg *)0x0) {
    self->base.field_0x10 = 0x105b719c/*ROM*/;
    usb_reg_bitfield_delete((UsbRegBitfield *)(uintptr_t)(&self->base),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d copy_rodata_block_to_sram @ 0x104aadcc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies five 32-bit constants from the ROM image into a contiguous SDRAM region.
 * summary:
 *   The function performs five direct memory assignments, moving values from the 0x105b8xxx
 *   ROM range to the 0x800490cc SDRAM range. No callees are invoked, and no MMIO or
 *   control-flow logic is present. The specific role of the destination data is not
 *   determinable from the pseudocode alone.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t usb_ep_status_reg_init_table(uint32_t param_1)

{
  _DAT_800490cc/*SDRAM*/ = _DAT_105b8cec/*ROM*/;
  _DAT_800490d0/*SDRAM*/ = _DAT_105b8cfc/*ROM*/;
  _DAT_800490d4/*SDRAM*/ = _DAT_105b8cec/*ROM*/;
  _DAT_800490d8/*SDRAM*/ = _DAT_105b8cf4/*ROM*/;
  _DAT_800490dc/*SDRAM*/ = _DAT_105b8d04/*ROM*/;
  return param_1;
}
