#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_ifd_table.h"
#include "exif_makernote_wrapper.h"

/* @k10d cls_105b6aa0_new @ 0x104a910e
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b6aa0; returns param_1)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b6aa0 (vtable 0x105b6aa0, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105b6aa0; returns param_1
 * @end */
ExifMakerNoteWrapper * exif_makernote_wrapper_new(ExifMakerNoteWrapper *self,uint8_t param_2)

{
  if ((self != (ExifMakerNoteWrapper *)0x0) ||
     (self = (ExifMakerNoteWrapper *)heap_alloc((void *)0x10), self != (ExifMakerNoteWrapper *)0x0)) {
    cls_105fa798_new((cls_105fa798 *)self);
    self->vtable = 0x105b6aa0/*ROM*/;
    self->ifd_table = (ExifIfdTable *)0x0;
    self->base_offset = 0;
    self->is_relative = param_2;
  }
  return self;
}

/* @k10d cls_105b6aa0_delete @ 0x104a9152
 * name: verified (structural evidence: stores vtable 0x105b6aa0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b6aa0 (vtable 0x105b6aa0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b6aa0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_makernote_wrapper_delete(ExifMakerNoteWrapper *self,uint param_2)

{
  if (self != (ExifMakerNoteWrapper *)0x0) {
    self->vtable = 0x105b6aa0/*ROM*/;
    cls_105fa798_delete((uint32_t *)self, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d check_flag_then_delegate @ 0x104a9188
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Returns 0 if a status check fails, otherwise delegates to a helper and returns its
 *   boolean result.
 * summary:
 *   Calls query_and_log_object_state as a guard; if it returns 0, the function returns 0.
 *   Otherwise it calls virtual_call_with_offset_adjust with the three original parameters
 *   and returns that result as a uint. The function acts as a simple conditional wrapper
 *   around virtual_call_with_offset_adjust.
 * @end */
uint exif_makernote_wrapper_write(ExifMakerNoteWrapper *self,int *param_2,void *param_3)

{
  int iVar1;
  bool bVar3;
  uint uVar2;
  
  iVar1 = exif_makernote_wrapper_write_header((uint32_t)(uintptr_t)self,(int *)(uint32_t)param_2);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    bVar3 = exif_makernote_wrapper_write_ifd((cls_105b6aa0 *)self,param_2,param_3);
    uVar2 = (uint)bVar3;
  }
  return uVar2;
}

/* @k10d update_object_field_and_notify_104a91aa @ 0x104a91aa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Stores a value into an object field, adjusts a related offset based on a flag, and
 *   calls a helper on a linked object.
 * summary:
 *   The function writes param_2 to offset 8 of the object pointed to by param_1. It calls
 *   read_two_bytes_from_heap_offset to get a value, then writes that value (plus 0 or
 *   param_2 depending on a byte at offset 0xc) to offset 0x28 of the object pointed to by
 *   the pointer at offset 4 of param_1. Finally, it calls layout_list_items_sequentially
 *   with the pointer at offset 4 as an argument. The specific roles of the objects and
 *   helpers are not determinable from the pseudocode alone.
 * @end */
void exif_makernote_wrapper_set_offset(ExifMakerNoteWrapper *self,int param_2)

{
  int iVar1;
  
  self->base_offset = (uint32_t)param_2;
  iVar1 = exif_makernote_wrapper_get_header_size((int)(uintptr_t)self/* B-3: stock r4 = param_1 */);
  if (self->is_relative != '\0') {
    param_2 = 0;
  }
  self->ifd_table->base_offset = (uint32_t)(iVar1 + param_2);
  exif_ifd_table_layout_offsets(self->ifd_table);
  return;
}

/* @k10d sum_two_helper_results @ 0x104a91de
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Returns the sum of two helper calls, one taking no args and one taking a pointer from
 *   param_1+4.
 * summary:
 *   Calls read_two_bytes_from_heap_offset() with no arguments and sum_two_values_plus_six()
 *   with the value at *(param_1+4), then returns their sum. It is virtual slot 4 of
 *   cls_105b6aa0, so param_1 is the object pointer and the second argument is an object
 *   field at offset 4. No camera subsystem is identifiable from the pseudocode or the
 *   unnamed callees.
 * @end */
int exif_makernote_wrapper_get_total_size(ExifMakerNoteWrapper *self)

{
  int iVar1;
  int iVar2;
  
  iVar1 = exif_makernote_wrapper_get_header_size((uint32_t)(uintptr_t)self);
  iVar2 = exif_ifd_table_get_total_size(self->ifd_table);
  return iVar1 + iVar2;
}
