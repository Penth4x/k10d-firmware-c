#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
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
cls_105b719c * usb_ep_status_reg_new(cls_105b719c *param_1,int param_2)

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
  if ((param_1 != (cls_105b719c *)0x0) ||
     (param_1 = (cls_105b719c *)heap_alloc((void *)0x48), puVar6 = (uint *)puVar5,
     param_1 != (cls_105b719c *)0x0)) {
    iVar3 = param_2 * 4;
    pvVar2 = *(void **)(DAT_800490cc/*SDRAM*/ + iVar3);
    iVar4 = *(int *)(iVar3 + -0x7ffef9dc);
    uVar1 = *(uint *)(iVar4 + 0xc) | *(uint *)(iVar4 + 8) | *(uint *)(iVar4 + 0x10) |
            *(uint *)(iVar4 + 0x14) | *(uint *)(iVar4 + 0x18) | *(uint *)(iVar4 + 0x1c) |
            *(uint *)(iVar4 + 0x20) | *(uint *)(iVar4 + 0x24) | *(uint *)(iVar4 + 0x28) |
            *(uint *)(iVar4 + 0x2c);
    *puVar6 = uVar1;
    cls_105b7448_new((cls_105b7448 *)param_1,pvVar2,0,uVar1,*puVar6);
    param_1->field_0x10 = 0x105b719c/*ROM*/;
    param_1->field_0x14 = **(uint32_t **)(iVar3 + -0x7ffef9dc);
    param_1->field_0x18 = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 4);
    param_1->field_0x1c = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 8);
    param_1->field_0x20 = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 0xc);
    param_1->field_0x24 = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 0x10);
    param_1->field_0x28 = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 0x14);
    param_1->field_0x2c = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 0x18);
    param_1->field_0x30 = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 0x1c);
    param_1->field_0x34 = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 0x20);
    param_1->field_0x38 = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 0x24);
    param_1->field_0x3c = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 0x28);
    param_1->field_0x40 = *(uint32_t *)(*(int *)(iVar3 + -0x7ffef9dc) + 0x2c);
    iVar3 = *(int *)(iVar3 + -0x7ffef9dc);
    param_1->field_0x44 =
         *(uint *)(iVar3 + 0xc) | *(uint *)(iVar3 + 0x10) | *(uint *)(iVar3 + 0x14) |
         *(uint *)(iVar3 + 0x18) | *(uint *)(iVar3 + 0x1c) | *(uint *)(iVar3 + 0x20) |
         *(uint *)(iVar3 + 0x24) | *(uint *)(iVar3 + 0x28);
  }
  return param_1;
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
void usb_ep_status_reg_delete(cls_105b719c *param_1,uint param_2)

{
  if (param_1 != (cls_105b719c *)0x0) {
    param_1->field_0x10 = 0x105b719c/*ROM*/;
    cls_105b7448_delete((cls_105b7448 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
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
