#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_desc_base.h"
#include "usb_config_desc.h"

/* @k10d cls_105b7dfc_new @ 0x104b05c0
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b7dfc; returns param_1)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7dfc (vtable 0x105b7dfc, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105b7dfc; returns param_1
 * @end */
int usb_config_desc_new(cls_105b7dfc *param_1,char param_2,uint32_t param_3,int param_4,int param_5,
                    uint32_t param_6,int param_7,int param_8)

{
  uint uVar1;
  
  if ((param_1 != (cls_105b7dfc *)0x0) ||
     (param_1 = (cls_105b7dfc *)heap_alloc((void *)0xc), param_1 != (cls_105b7dfc *)0x0)) {
    usb_desc_base_new((cls_105b7e2c *)param_1,
                     (uint)(byte)(*(char *)(param_7 + 0x10) + '\t' + *(char *)(param_8 + 0x10)),2);
    param_1->field_0x8 = 0x105b7dfc/*ROM*/;
    usb_desc_base_set_u8(&param_1->base_105b7e2c,9,0);
    usb_desc_base_set_u16(&param_1->base_105b7e2c,param_1->field_0x4,2,1);
    if (param_4 != 0) {
      usb_desc_base_set_u8(&param_1->base_105b7e2c,7,1);
    }
    usb_desc_base_set_u8(&param_1->base_105b7e2c,*(uint8_t *)(param_7 + 5),4);
    usb_desc_base_set_u8(&param_1->base_105b7e2c,param_2 + '\x01',5);
    usb_desc_base_set_u8(&param_1->base_105b7e2c,param_3,6);
    uVar1 = 0xc0;
    if (*(char *)(param_5 + 0x105f9c01/*ROM*/) == '\0') {
      uVar1 = 0x80;
    }
    if (*(char *)(param_5 + 0x105f9c03/*ROM*/) != '\0') {
      uVar1 = uVar1 | 0x20;
    }
    usb_desc_base_set_u8(&param_1->base_105b7e2c,uVar1,7);
    usb_desc_base_set_u8(&param_1->base_105b7e2c,(int)(*(ushort *)(param_5 * 2 + 0x105f9c06/*ROM*/) + 2) >> 1 & 0xff,8);
    uVar1 = usb_config_desc_append_subdescs((int *)param_1,param_7,9);
    usb_config_desc_append_subdescs((int *)param_1,param_8,uVar1);
  }
  return (int)param_1;
}

/* @k10d cls_105b7dfc_delete @ 0x104b06d4
 * name: verified (structural evidence: stores vtable 0x105b7dfc to *this; heap_free(this) under (param_2 & 1))
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7dfc (vtable 0x105b7dfc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7dfc to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_config_desc_delete(cls_105b7dfc *param_1,uint param_2)

{
  if (param_1 != (cls_105b7dfc *)0x0) {
    param_1->field_0x8 = 0x105b7dfc/*ROM*/;
    usb_desc_base_delete((cls_105b7e2c *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d iterate_and_dispatch_byte_records @ 0x104b070c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over a count of byte records in param_2, calling check_and_copy_buffer_region
 *   for each with a pointer and length.
 * summary:
 *   The function reads a count from offset 5 of param_2. It loops, calling an unknown
 *   function at 0x1052081e to retrieve a pointer to a record, then calls
 *   check_and_copy_buffer_region with param_1, the record pointer, the record length (byte
 *   at offset 1 of the record), and an accumulator param_3. The accumulator is updated by
 *   adding the record length and masking to 8 bits. The final accumulator value is
 *   returned. The specific role of the records and the dispatch function is not clear from
 *   the pseudocode alone.
 * @end */
uint usb_config_desc_append_subdescs(int *param_1,int param_2,uint param_3)

{
  byte bVar1;
  uint32_t *puVar2;
  byte bVar3;
  
  bVar3 = 0;
  if (*(char *)(param_2 + 5) != '\0') {
    do {
      puVar2 = (uint32_t *)FUN_1052081e((int *)(param_2),bVar3,0);
      bVar1 = *(byte *)(puVar2 + 1);
      usb_desc_base_copy_bytes(param_1,(uint8_t *)*puVar2,(uint)bVar1,param_3);
      param_3 = bVar1 + param_3 & 0xff;
      bVar3 = bVar3 + 1;
    } while (bVar3 < *(byte *)(param_2 + 5));
  }
  return param_3;
}
