#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_reg_bitfield.h"
#include "usb_ep_cmd_reg.h"

/* @k10d cls_105b709c_new @ 0x104aab4c
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105b709c; returns param_1)
 * unit: 209_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b709c (vtable 0x105b709c, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105b709c; returns param_1
 * @end */
UsbEpCmdReg * usb_ep_cmd_reg_new(UsbEpCmdReg *self,int param_2)

{
  int iVar1;
  void *pvVar2;
  uint8_t *puVar3;
  uint *puVar4;
  uint8_t auStack_10 [4];
  
  puVar3 = auStack_10;
  puVar4 = (uint *)auStack_10;
  if ((self != (UsbEpCmdReg *)0x0) ||
     (self = (UsbEpCmdReg *)heap_alloc((void *)0x20), puVar4 = (uint *)puVar3,
     self != (UsbEpCmdReg *)0x0)) {
    pvVar2 = *(void **)(DAT_800490b8/*SDRAM*/ + param_2 * 4);
    iVar1 = param_2 * 0x10;
    *puVar4 = *(uint *)(iVar1 + 0x105b7054/*ROM*/) | *(uint *)(iVar1 + 0x105b7058/*ROM*/);
    usb_reg_bitfield_new((UsbRegBitfield *)(uintptr_t)(&self->base),pvVar2,0,0,*puVar4);
    self->base.field_0x10 = 0x105b709c/*ROM*/;
    self->cmd_masks[0] = *(uint32_t *)(iVar1 + 0x105b704c/*ROM*/);
    self->cmd_masks[1] = *(uint32_t *)(iVar1 + 0x105b7050/*ROM*/);
    self->cmd_masks[2] = *(uint32_t *)(iVar1 + 0x105b7054/*ROM*/);
  }
  return self;
}

/* @k10d cls_105b709c_delete @ 0x104aabc6
 * name: verified (structural evidence: stores vtable 0x105b709c to *this; heap_free(this) under (param_2 & 1))
 * unit: 209_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b709c (vtable 0x105b709c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b709c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_ep_cmd_reg_delete(UsbEpCmdReg *self,uint param_2)

{
  if (self != (UsbEpCmdReg *)0x0) {
    self->base.field_0x10 = 0x105b709c/*ROM*/;
    usb_reg_bitfield_delete((UsbRegBitfield *)(uintptr_t)(&self->base),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d copy_rodata_to_sram_104aabfe @ 0x104aabfe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copes six 32-bit constants from ROM to SDRAM.
 * summary:
 *   The function performs a simple block copy of six 32-bit values from the ROM region
 *   (0x105b8cd4-0x105b8ce0) to the SDRAM region (0x800490b8-0x800490c8). No callees are
 *   invoked, and no control flow or conditional logic is present. The specific purpose of
 *   the copied data is not determinable from the pseudocode alone.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t usb_ep_cmd_reg_init_table(uint32_t param_1)

{
  _DAT_800490b8/*SDRAM*/ = _DAT_105b8cd4/*ROM*/;
  _DAT_800490bc/*SDRAM*/ = _DAT_105b8cdc/*ROM*/;
  _DAT_800490c0/*SDRAM*/ = _DAT_105b8cd4/*ROM*/;
  _DAT_800490c4/*SDRAM*/ = _DAT_105b8cd8/*ROM*/;
  _DAT_800490c8/*SDRAM*/ = _DAT_105b8ce0/*ROM*/;
  return param_1;
}
