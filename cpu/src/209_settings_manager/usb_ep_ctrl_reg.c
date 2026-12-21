#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_reg_bitfield.h"
#include "usb_ep_ctrl_reg.h"

/* @k10d cls_105b703c_new @ 0x104aa8dc
 * name: verified (structural evidence: heap_alloc(0x5c) when NULL; stores vtable 0x105b703c; returns param_1)
 * unit: 209_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b703c (vtable 0x105b703c, 0x5c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x5c) when NULL; stores vtable 0x105b703c; returns param_1
 * @end */
UsbEpCtrlReg * usb_ep_ctrl_reg_new(UsbEpCtrlReg *self,int param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  void *pvVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;
  int iVar14;
  uint8_t *puVar15;
  uint *puVar16;
  uint8_t auStack_38 [4];
  
  puVar15 = auStack_38;
  puVar16 = (uint *)auStack_38;
  if ((self != (UsbEpCtrlReg *)0x0) ||
     (self = (UsbEpCtrlReg *)heap_alloc((void *)0x5c), puVar16 = (uint *)puVar15,
     self != (UsbEpCtrlReg *)0x0)) {
    iVar12 = param_2 * 4;
    pvVar5 = *(void **)(DAT_800490a4/*SDRAM*/ + iVar12);
    iVar14 = *(int *)(iVar12 + -0x7ffef9f0);
    uVar6 = *(uint *)(iVar14 + 0x1c);
    uVar7 = *(uint *)(iVar14 + 0x20);
    uVar8 = *(uint *)(iVar14 + 0x24);
    uVar9 = *(uint *)(iVar14 + 0x28);
    uVar10 = *(uint *)(iVar14 + 0x2c);
    uVar13 = *(uint *)(iVar14 + 0x30);
    uVar11 = *(uint *)(iVar14 + 0x34);
    uVar4 = *(uint *)(iVar14 + 0x38);
    uVar3 = *(uint *)(iVar14 + 0x40);
    uVar2 = *(uint *)(iVar14 + 0x3c);
    uVar1 = *(uint *)(iVar14 + 0x44);
    *puVar16 = *(uint *)(iVar14 + 0x10) | *(uint *)(iVar14 + 0xc) | uVar6 | uVar7 | uVar8 | uVar9 |
               uVar10 | uVar13 | uVar11 | uVar4 | uVar3 | uVar2 | uVar1;
    usb_reg_bitfield_new((UsbRegBitfield *)(uintptr_t)(&self->base),pvVar5,
                     uVar6 | uVar7 | uVar8 | uVar9 | uVar10 | uVar13 | uVar11 | uVar4 | uVar3 |
                     uVar2 | uVar1,0,*puVar16);
    self->base.field_0x10 = 0x105b703c/*ROM*/;
    self->bitmasks[0] = **(uint32_t **)(iVar12 + -0x7ffef9f0);
    self->bitmasks[1] = *(uint32_t *)(*(int *)(iVar12 + -0x7ffef9f0) + 4);
    self->bitmasks[2] = *(uint32_t *)(*(int *)(iVar12 + -0x7ffef9f0) + 8);
    self->bitmasks[3] = *(uint32_t *)(*(int *)(iVar12 + -0x7ffef9f0) + 0xc);
    self->bitmasks[4] = *(uint32_t *)(*(int *)(iVar12 + -0x7ffef9f0) + 0x10);
    self->bitmasks[5] = *(uint32_t *)(*(int *)(iVar12 + -0x7ffef9f0) + 0x14);
    self->bitmasks[6] = *(uint32_t *)(*(int *)(iVar12 + -0x7ffef9f0) + 0x18);
    self->bitmasks[7] = *(uint32_t *)(*(int *)(iVar12 + -0x7ffef9f0) + 0x1c);
    self->bitmasks[8] = *(uint32_t *)(*(int *)(iVar12 + -0x7ffef9f0) + 0x20);
    self->bitmasks[9] = *(uint32_t *)(*(int *)(iVar12 + -0x7ffef9f0) + 0x24);
    self->bitmasks[10] = *(uint32_t *)(*(int *)(iVar12 + -0x7ffef9f0) + 0x28);
    self->bitmasks[11] = *(uint32_t *)(*(int *)(iVar12 + -0x7ffef9f0) + 0x2c);
    self->bitmasks[12] = *(uint32_t *)(*(int *)(iVar12 + -0x7ffef9f0) + 0x30);
    self->bitmasks[13] = *(uint32_t *)(*(int *)(iVar12 + -0x7ffef9f0) + 0x34);
    self->bitmasks[14] = *(uint32_t *)(*(int *)(iVar12 + -0x7ffef9f0) + 0x38);
    self->bitmasks[15] = *(uint32_t *)(*(int *)(iVar12 + -0x7ffef9f0) + 0x40);
    self->bitmasks[16] = *(uint32_t *)(*(int *)(iVar12 + -0x7ffef9f0) + 0x3c);
    iVar12 = *(int *)(iVar12 + -0x7ffef9f0);
    self->combined_mask =
         *(uint *)(iVar12 + 0x1c) | *(uint *)(iVar12 + 0x20) | *(uint *)(iVar12 + 0x24) |
         *(uint *)(iVar12 + 0x28) | *(uint *)(iVar12 + 0x2c) | *(uint *)(iVar12 + 0x30) |
         *(uint *)(iVar12 + 0x34) | *(uint *)(iVar12 + 0x38) | *(uint *)(iVar12 + 0x40) |
         *(uint *)(iVar12 + 0x3c);
  }
  return self;
}

/* @k10d cls_105b703c_delete @ 0x104aaac4
 * name: verified (structural evidence: stores vtable 0x105b703c to *this; heap_free(this) under (param_2 & 1))
 * unit: 209_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b703c (vtable 0x105b703c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b703c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_ep_ctrl_reg_delete(UsbEpCtrlReg *self,uint param_2)

{
  if (self != (UsbEpCtrlReg *)0x0) {
    self->base.field_0x10 = 0x105b703c/*ROM*/;
    usb_reg_bitfield_delete((UsbRegBitfield *)(uintptr_t)(&self->base),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d call_helper_with_param_and_field5 @ 0x104aaafc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 209_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls merge_masked_word_fields passing param_1 and its 5th element twice as the second
 *   and third arguments.
 * summary:
 *   A one-line wrapper that forwards param_1 and param_1[5] to the callee
 *   merge_masked_word_fields. No local state is modified and no return value is used. The
 *   role of merge_masked_word_fields is unknown, so the camera subsystem cannot be
 *   inferred.
 * @end */
void usb_ep_ctrl_reg_apply_default(UsbEpCtrlReg *self)

{
  usb_reg_bitfield_write_masked((UsbRegBitfield *)(uintptr_t)((uint32_t *)self),self->bitmasks[0],self->bitmasks[0]);
  return;
}

/* @k10d initialize_sram_pointer_block @ 0x104aab10
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 209_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copes five 32-bit constants from ROM into a contiguous SDRAM block.
 * summary:
 *   The function writes five fixed 32-bit values from the ROM region
 *   (0x105b8ce8-0x105b8d00) into consecutive 32-bit slots in SDRAM starting at 0x800490a4.
 *   There are no function calls, so the behavior is purely a static data initialization.
 *   The specific role of the destination block is not determinable from the pseudocode
 *   alone.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t usb_ep_ctrl_reg_init_table(uint32_t param_1)

{
  _DAT_800490a4/*SDRAM*/ = _DAT_105b8ce8/*ROM*/;
  _DAT_800490a8/*SDRAM*/ = _DAT_105b8cf8/*ROM*/;
  _DAT_800490ac/*SDRAM*/ = _DAT_105b8ce8/*ROM*/;
  _DAT_800490b0/*SDRAM*/ = _DAT_105b8cf0/*ROM*/;
  _DAT_800490b4/*SDRAM*/ = _DAT_105b8d00/*ROM*/;
  return param_1;
}
