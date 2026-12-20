#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_image_slot_table.h"
#include "exif_tag_filler_base.h"
#include "makernote_sig_matcher.h"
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

/* @k10d query_and_log_object_state @ 0x104a91fe
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Queries a virtual method on param_2, logs a result string based on the return value,
 *   and returns the result of another virtual query.
 * summary:
 *   The function calls virtual slot 8 (offset 0x44) on the object pointed to by param_2.
 *   Based on whether the return value is zero, it selects one of two string constants
 *   (DAT_105b5ad8 or DAT_105b5ad6). It then calls virtual slot 2 (offset 0x14) on two
 *   different objects (derived from param_1 and param_2) to log these strings along with
 *   data from param_1 and a global pointer _DAT_80049080. Finally, it calls virtual slot 9
 *   (offset 0x4c) on param_2 and returns whether that result is zero. The specific camera
 *   subsystem is not identifiable from the pseudocode alone.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool exif_makernote_wrapper_write_header(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  void *puStack_c;
  uint8_t *rec;
  
  iVar1 = (((vtbl_entry*)(*param_2))[8].fn)((int)((vtbl_entry*)(*param_2))[8].adj + (int)param_2);
  if (iVar1 == 0) {
    puStack_c = &DAT_105b5ad8/*ROM*/;
  }
  else {
    puStack_c = &DAT_105b5ad6/*ROM*/;
  }
  /* the maker-note layout record (stock: ld @0x80049080): u16 fields, the source pointer at +0x14 */
  rec = *(uint8_t **)0x80049080;
  iVar1 = *param_2;
  iVar2 = (int)*(short *)(iVar1 + 0x10) + (int)param_2;
  if (*(char *)(param_1 + 0xc) == '\0') {
    (((vtbl_entry*)(iVar1))[2].fn)(iVar2,0x105b5ac4/*ROM: "AOC\0"*/,(uint32_t)*(uint16_t *)rec,
                                    *(uint32_t *)(param_1 + 8));
    (((vtbl_entry*)(*param_2))[2].fn)
              ((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,puStack_c,2,
               *(int *)(param_1 + 8) + (uint)*(uint16_t *)(rec + 6));
    iVar1 = *param_2;
  }
  else {
    (((vtbl_entry*)(iVar1))[2].fn)
              (iVar2,*(uint32_t *)(rec + 0x14),(uint32_t)*(uint16_t *)(rec + 0xa),*(uint32_t *)(param_1 + 8));
    (((vtbl_entry*)(*param_2))[2].fn)
              ((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,puStack_c,2,
               *(int *)(param_1 + 8) + (uint)*(uint16_t *)(rec + 0x10));
    iVar1 = *param_2;
  }
  iVar1 = (((vtbl_entry*)(iVar1))[9].fn)((int)((vtbl_entry*)(iVar1))[9].adj + (int)param_2);
  return iVar1 == 0;
}

/* @k10d virtual_call_with_offset_adjust @ 0x104a92da
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes virtual methods on param_2 and adjusts an offset field in a heap object before
 *   calling dispatch_event_to_subscribers.
 * summary:
 *   Checks a flag at param_1+0xc. If set, calls virtual slot 6 on param_2 to save a value,
 *   calls virtual slot 5 to set a field at param_1+8, then calls
 *   dispatch_event_to_subscribers. If param_3 is non-null, it allocates/gets an object,
 *   subtracts the param_1+8 value from an offset at +0x30, calls
 *   dispatch_event_to_subscribers, and restores the offset. Finally, it restores the saved
 *   value via virtual slot 5. Returns the result of dispatch_event_to_subscribers.
 * @end */
bool exif_makernote_wrapper_write_ifd(void *param_1,int *param_2,void *param_3)

{
  uint32_t uVar1;
  void *pvVar2;
  int iVar3;
  bool bVar4;
  int iVar5;
  
  if (*(char *)((int)param_1 + 0xc) == '\0') {
    bVar4 = exif_ifd_table_write((ExifIfdTable *)(uintptr_t)(*(int *)((int)param_1 + 4)),param_2,(int)param_3);
  }
  else {
    uVar1 = (((vtbl_entry*)(*param_2))[6].fn)((int)((vtbl_entry*)(*param_2))[6].adj + (int)param_2,param_2,param_3);
    (((vtbl_entry*)(*param_2))[5].fn)
              ((int)((vtbl_entry*)(*param_2))[5].adj + (int)param_2,*(uint32_t *)((int)param_1 + 8));
    if (param_3 == 0) {
      bVar4 = exif_ifd_table_write((ExifIfdTable *)(uintptr_t)(*(int *)((int)param_1 + 4)),param_2,0);
    }
    else {
      pvVar2 = (void *)exif_tag_filler_base_get_source((ExifTagFillerBase *)(uintptr_t)((uint32_t *)(param_3)));
      iVar3 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(pvVar2),1);
      iVar5 = *(int *)(iVar3 + 0x30);
      *(int *)(iVar3 + 0x30) = iVar5 - *(int *)((int)param_1 + 8);
      bVar4 = exif_ifd_table_write((ExifIfdTable *)(uintptr_t)(*(int *)((int)param_1 + 4)),param_2,(int)param_3);
      *(int *)(iVar3 + 0x30) = iVar5;
    }
    (((vtbl_entry*)(*param_2))[5].fn)((int)((vtbl_entry*)(*param_2))[5].adj + (int)param_2,uVar1);
  }
  return bVar4;
}

/* @k10d read_two_bytes_from_heap_offset @ 0x104a93a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 207_settings_registry (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint16_t exif_makernote_wrapper_get_header_size(int param_1)

{
  int iVar1;
  
  if (*(char *)(param_1 + 0xc) == '\0') {
    iVar1 = 2;
  }
  else {
    iVar1 = 0xc;
  }
  return *(uint16_t *)(iVar1 + _DAT_80049080/*SDRAM*/);
}

/* @k10d store_result_in_global_104a93ba @ 0x104a93ba
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls an unknown function and stores its return value into a global variable.
 * summary:
 *   The function invokes makernote_sig_matcher_get_instance and assigns the returned value to
 *   the global variable at 0x80049080. No other operations or side effects are visible in
 *   the pseudocode.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void exif_makernote_wrapper_init_statics(void)

{
  _DAT_80049080/*SDRAM*/ = (uint32_t)(uintptr_t)makernote_sig_matcher_get_instance();
  return;
}
