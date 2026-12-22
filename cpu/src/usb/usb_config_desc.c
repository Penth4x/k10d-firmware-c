#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_desc_base.h"
#include "usb_config_desc.h"
#include "usb_desc_helpers.h"

/* @k10d cls_105b7dfc_new @ 0x104b05c0
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b7dfc; returns param_1)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7dfc (vtable 0x105b7dfc, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105b7dfc; returns param_1
 * @end */
UsbConfigDesc *usb_config_desc_new(UsbConfigDesc *self, char cfg_idx, uint32_t str_idx, int other_speed,
                                   int power_idx, uint32_t param_6, int iface_list, int ep_list)
{
  uint uVar1;

  (void)param_6;
  if ((self != (UsbConfigDesc *)0x0) ||
     (self = (UsbConfigDesc *)heap_alloc((void *)sizeof(UsbConfigDesc)), self != (UsbConfigDesc *)0x0)) {
    usb_desc_base_new(&self->base,
                     (int)(uint)(byte)(*(char *)(iface_list + 0x10) + '\t' + *(char *)(ep_list + 0x10)), 2);
    self->base.vtable = 0x105b7dfc/*ROM*/;
    usb_desc_base_set_u8(&self->base, 9, 0);
    usb_desc_base_set_u16(&self->base, self->base.len, 2, 1);
    if (other_speed != 0) {
      usb_desc_base_set_u8(&self->base, 7, 1);
    }
    usb_desc_base_set_u8(&self->base, *(uint8_t *)(iface_list + 5), 4);
    usb_desc_base_set_u8(&self->base, (uint8_t)(cfg_idx + '\x01'), 5);
    usb_desc_base_set_u8(&self->base, (uint8_t)str_idx, 6);
    uVar1 = 0xc0;
    if (*(char *)(power_idx + 0x105f9c01/*ROM*/) == '\0') {
      uVar1 = 0x80;
    }
    if (*(char *)(power_idx + 0x105f9c03/*ROM*/) != '\0') {
      uVar1 = uVar1 | 0x20;
    }
    usb_desc_base_set_u8(&self->base, (uint8_t)uVar1, 7);
    usb_desc_base_set_u8(&self->base, (uint8_t)((int)(*(ushort *)(power_idx * 2 + 0x105f9c06/*ROM*/) + 2) >> 1 & 0xff), 8);
    uVar1 = usb_config_desc_append_subdescs(self, iface_list, 9);
    usb_config_desc_append_subdescs(self, ep_list, uVar1);
  }
  return self;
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
void usb_config_desc_delete(UsbConfigDesc *self, uint param_2)
{
  if (self != (UsbConfigDesc *)0x0) {
    self->base.vtable = 0x105b7dfc/*ROM*/;
    usb_desc_base_delete(&self->base, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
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
uint usb_config_desc_append_subdescs(UsbConfigDesc *self, int list, uint offset)
{
  byte bVar1;
  uint32_t *puVar2;
  byte bVar3;

  bVar3 = 0;
  if (*(char *)(list + 5) != '\0') {
    do {
      puVar2 = (uint32_t *)FUN_1052081e((int *)list, bVar3, 0);
      bVar1 = *(byte *)(puVar2 + 1);
      usb_desc_base_copy_bytes(&self->base, (uint8_t *)*puVar2, (int)(uint)bVar1, (int)offset);
      offset = bVar1 + offset & 0xff;
      bVar3 = bVar3 + 1;
    } while (bVar3 < *(byte *)(list + 5));
  }
  return offset;
}
