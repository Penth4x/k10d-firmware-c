/* ExifTagVisitorBase (cls_105b57dc) + ExifMakerNoteVisitor (cls_105b5834) — 8 methods in Unit 204. */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"
#include "exif_makernote_visitor.h"
#include "imaging_ctx_ops.h"

/* @k10d exif_tag_visitor_base_new @ 0x1049b30c
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b57dc; returns param_1)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b57dc (vtable 0x105b57dc, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b57dc; returns param_1
 * @end */
void exif_tag_visitor_base_new(ExifTagVisitorBase *self)
{
  if ((self != NULL) ||
      (self = (ExifTagVisitorBase *)heap_alloc((void *)sizeof(ExifTagVisitorBase)), self != NULL)) {
    self->vtable = EXIF_TAG_VISITOR_BASE_VTABLE;
  }
}

/* @k10d exif_tag_visitor_base_delete @ 0x1049b32c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b57dc: resets the vtable and frees the object when
 *   the heap flag bit0 is set.
 * summary:
 *   Writes the vtable pointer 0x105b57dc back into the object header (param_1) to mark it
 *   deleted. If param_2 bit0 is set, calls heap_free on the object. Called by the deleting
 *   destructors of cls_105b5834 and cls_1061e22c, indicating it is the base-class deleting
 *   destructor for cls_105b57dc.
 * @end */
void exif_tag_visitor_base_delete(ExifTagVisitorBase *self, uint flags)
{
  if (self != NULL) {
    self->vtable = EXIF_TAG_VISITOR_BASE_VTABLE;
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d exif_makernote_visitor_new @ 0x1049b728
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105b5834; returns param_1)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5834 (vtable 0x105b5834, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105b5834; returns param_1
 * @end */
ExifMakerNoteVisitor *exif_makernote_visitor_new(ExifMakerNoteVisitor *self)
{
  if ((self != NULL) ||
      (self = (ExifMakerNoteVisitor *)heap_alloc((void *)sizeof(ExifMakerNoteVisitor)), self != NULL)) {
    exif_tag_visitor_base_new((ExifTagVisitorBase *)self);
    cls_105b9734_new((cls_105b9734 *)&self->image_rec);
    self->vtable = EXIF_MN_VISITOR_VTABLE;
    self->sub_vtable = EXIF_MN_VISITOR_SUB_VTABLE;
    self->ifd_wrapper = NULL;
    self->photo_info = NULL;
    self->thumb_subimage = NULL;
  }
  return self;
}

/* @k10d exif_makernote_visitor_delete @ 0x1049b780
 * name: verified (structural evidence: stores vtable 0x105b5834 to *this; heap_free(this) under (param_2 & 1))
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5834 (vtable 0x105b5834): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5834 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_makernote_visitor_delete(ExifMakerNoteVisitor *self, uint flags)
{
  if (self != NULL) {
    self->vtable = EXIF_MN_VISITOR_VTABLE;
    self->sub_vtable = EXIF_MN_VISITOR_SUB_VTABLE;
    imaging_ctx_reset_vtable_and_free_if_flagged(&self->image_rec, 0);
    exif_tag_visitor_base_delete((ExifTagVisitorBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d exif_makernote_visitor_walk @ 0x1049b7ce
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes param_3 and param_2 into object fields at offsets 4 and 0xc, then calls a helper
 *   with the new field value.
 * summary:
 *   The function stores param_3 at *(param_1+4) and param_2 at *(param_1+0xc). It then
 *   calls traverse_tree_with_virtual_handlers with the newly written field at offset 4, the
 *   value at *(param_2+4), and two zero arguments. No camera-specific subsystem is evident
 *   from the code or the single unnamed callee.
 * @end */
void exif_makernote_visitor_walk(ExifMakerNoteVisitor *self, void *ifd_wrapper, ExifImageRecord *image_rec)
{
  uint32_t *w = (uint32_t *)ifd_wrapper;
  self->image_rec = image_rec;
  self->ifd_wrapper = ifd_wrapper;
  traverse_tree_with_virtual_handlers((uint32_t)(uintptr_t)&self->image_rec, w[1], 0, 0);
}

/* @k10d exif_makernote_visitor_begin_ifd @ 0x1049b7ee
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a pointer field, sets a derived offset field, and calls a helper with the
 *   pointer and 1.
 * summary:
 *   Reads the int at offset 4 of the object. If non-zero, writes that value plus 0xf4 to
 *   offset 0x10, calls exif_image_rec_get_subimage with the value and 1, and stores the
 *   result at offset 0x14. Returns whether the offset-4 field was non-zero. The callee
 *   exif_image_rec_get_subimage is not named, so the subsystem role is not determinable.
 * @end */
bool exif_makernote_visitor_begin_ifd(ExifMakerNoteVisitor *self)
{
  ExifImageRecord *rec = self->image_rec;
  if (rec != NULL) {
    self->photo_info = &rec->photo_info;
    self->thumb_subimage = exif_image_rec_get_subimage(rec, 1);
  }
  return rec != NULL;
}

/* @k10d exif_makernote_visitor_on_tag @ 0x1049b81e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 204_settings_manager (unit names are model-proposed)
 * @end */
uint32_t exif_makernote_visitor_on_tag(ExifMakerNoteVisitor *self, uint16_t *tag_entry, int ifd_id)
{
  uint32_t tag_arg = (uint32_t)(uintptr_t)tag_entry;

  if (ifd_id != 4) {
    return 0;
  }
  switch (*tag_entry) {
  case 0x0002: exif_mn_parse_preview_size(self, tag_arg); break;
  case 0x0003: exif_mn_parse_preview_len(self, tag_entry); break;
  case 0x0004: exif_mn_parse_preview_start(self, tag_entry); break;
  case 0x0008: exif_mn_parse_quality(self, tag_arg); break;
  case 0x000c: exif_mn_parse_flash_mode(self, tag_arg); break;
  case 0x000d: exif_mn_parse_focus_mode(self, tag_arg); break;
  case 0x000e: exif_mn_parse_af_point(self, tag_arg); break;
  case 0x0018: exif_mn_parse_exposure_mode(self, tag_arg); break;
  case 0x0019: exif_mn_parse_white_balance(self, tag_arg); break;
  case 0x001f: exif_mn_parse_saturation(self, tag_arg); break;
  case 0x0020: exif_mn_parse_contrast(self, tag_arg); break;
  case 0x0021: exif_mn_parse_sharpness(self, tag_arg); break;
  case 0x0033: exif_mn_parse_picture_mode(self, tag_arg); break;
  case 0x0034: exif_mn_parse_drive_mode(self, tag_arg); break;
  case 0x0037: exif_mn_parse_color_space(self, tag_arg); break;
  case 0x003e: exif_mn_parse_preview_borders(self, tag_arg); break;
  case 0x003f: exif_mn_parse_lens_type(self, tag_arg); break;
  case 0x004d: exif_mn_parse_tag_004d(self, tag_entry); break;
  case 0x004f: exif_mn_parse_image_tone(self, tag_arg); break;
  case 0x0050: exif_mn_parse_tag_0050(self, tag_arg); break;
  case 0x0222: exif_mn_parse_tag_0222(self, tag_arg); break;
  default: break;
  }
  return 1;
}

/* @k10d exif_makernote_visitor_end_ifd @ 0x1049b972
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 204_settings_manager (address-natural: after exif_makernote_visitor_on_tag 0x1049b81e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_makernote_visitor_end_ifd(void)
{
  return 0;
}

/* @k10d exif_mn_parse_preview_size @ 0x1049b976
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes two 16-bit values returned by read_u16_from_struct_array into consecutive words
 *   of a pointer field.
 * summary:
 *   Dereferences the pointer at offset 0x14 of param_1 and stores the result of
 *   read_u16_from_struct_array(param_2,0) into the first word and
 *   read_u16_from_struct_array(param_2,1) into the second word. The callee
 *   read_u16_from_struct_array is unnamed, so the specific data being stored is unknown.
 *   This is a virtual method slot 4 of cls_105b5834.
 * @end */
void exif_mn_parse_preview_size(ExifMakerNoteVisitor *self,int param_2)

{
  ushort uVar1;
  int iVar2;
  uint *puVar3;
  
  puVar3 = (uint *)self->thumb_subimage;
  uVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  *puVar3 = (uint)uVar1;
  iVar2 = (int)(uintptr_t)self->thumb_subimage;
  uVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),1);
  *(uint *)(iVar2 + 4) = (uint)uVar1;
  return;
}

/* @k10d exif_mn_parse_preview_start @ 0x1049b9aa
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Computes a value by optionally adding an offset from a linked structure and stores the
 *   result in a target field.
 * summary:
 *   The function checks a byte at offset 0x18 (via a pointer at param_1+0xc) to determine
 *   if an adjustment is needed. It calls read_table_entry_by_index with param_2 and 0 to
 *   get a base value. If the check byte is non-zero, it adds an integer from offset 0x14
 *   (via the same pointer) to the base value. The final result is written to offset 0x34
 *   (via a pointer at param_1+0x14). The specific camera subsystem role is not determinable
 *   from the provided pseudocode and unknown callee.
 * @end */
void exif_mn_parse_preview_start(ExifMakerNoteVisitor *self,void *param_2)

{
  int iVar1;
  
  if (*(char *)((int)(uintptr_t)self->ifd_wrapper + 0xc) == '\0') {
    iVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_2),0);
  }
  else {
    iVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_2),0);
    iVar1 = iVar1 + *(int *)((int)(uintptr_t)self->ifd_wrapper + 8);
  }
  *(int *)((int)(uintptr_t)self->thumb_subimage + 0x30) = iVar1;
  return;
}

/* @k10d exif_mn_parse_preview_len @ 0x1049b9ea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void exif_mn_parse_preview_len(ExifMakerNoteVisitor *self,void *param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = (int)(uintptr_t)self->thumb_subimage;
  uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_2),0);
  *(uint32_t *)(iVar2 + 0x18) = uVar1;
  return;
}

/* @k10d exif_mn_parse_saturation @ 0x1049ba08
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Maps a 0-12 index from a callee to a 1-13 value and stores it in a struct field.
 * summary:
 *   Calls read_u16_from_struct_array with param_2 and 0 to obtain an index. Uses a switch
 *   statement to increment the index by 1 if it is between 0 and 12, otherwise sets it to
 *   0. Writes the resulting value to the memory location at *(param_1 + 0x10) + 8. The
 *   specific camera subsystem role is unclear without more context on the callee or struct.
 * @end */
void exif_mn_parse_saturation(ExifMakerNoteVisitor *self,int param_2)

{
  uint32_t uVar1;
  uint16_t uVar2;
  
  uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  switch(uVar2) {
  case 0:
    uVar1 = 1;
    break;
  case 1:
    uVar1 = 2;
    break;
  case 2:
    uVar1 = 3;
    break;
  case 3:
    uVar1 = 4;
    break;
  case 4:
    uVar1 = 5;
    break;
  case 5:
    uVar1 = 6;
    break;
  case 6:
    uVar1 = 7;
    break;
  case 7:
    uVar1 = 8;
    break;
  case 8:
    uVar1 = 9;
    break;
  case 9:
    uVar1 = 10;
    break;
  case 10:
    uVar1 = 0xb;
    break;
  case 0xb:
    uVar1 = 0xc;
    break;
  case 0xc:
    uVar1 = 0xd;
    break;
  default:
    uVar1 = 0;
  }
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 8) = uVar1;
  return;
}

/* @k10d exif_mn_parse_sharpness @ 0x1049ba6e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Maps a 0-12 index from a callee to a 1-13 value and stores it in a struct field.
 * summary:
 *   Calls read_u16_from_struct_array with param_2 and 0 to obtain an index. Uses a switch
 *   statement to increment the index by 1 if it is between 0 and 12, otherwise sets it to
 *   0. Writes the resulting value to the memory location at *(param_1 + 0x10) + 0x10. The
 *   caller is a virtual method of an unknown class.
 * @end */
void exif_mn_parse_sharpness(ExifMakerNoteVisitor *self,int param_2)

{
  uint32_t uVar1;
  uint16_t uVar2;
  
  uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  switch(uVar2) {
  case 0:
    uVar1 = 1;
    break;
  case 1:
    uVar1 = 2;
    break;
  case 2:
    uVar1 = 3;
    break;
  case 3:
    uVar1 = 4;
    break;
  case 4:
    uVar1 = 5;
    break;
  case 5:
    uVar1 = 6;
    break;
  case 6:
    uVar1 = 7;
    break;
  case 7:
    uVar1 = 8;
    break;
  case 8:
    uVar1 = 9;
    break;
  case 9:
    uVar1 = 10;
    break;
  case 10:
    uVar1 = 0xb;
    break;
  case 0xb:
    uVar1 = 0xc;
    break;
  case 0xc:
    uVar1 = 0xd;
    break;
  default:
    uVar1 = 0;
  }
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 0x10) = uVar1;
  return;
}

/* @k10d exif_mn_parse_contrast @ 0x1049bad2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Maps a 0-12 input value to 1-13 (or 0) and stores the result in a struct field.
 * summary:
 *   Calls read_u16_from_struct_array with param_2 and 0 to obtain an index. Uses a switch
 *   statement to increment the index by 1 if it is between 0 and 12, otherwise sets it to
 *   0. Writes the resulting value to the memory location at *(param_1 + 0x10) + 0xc. The
 *   specific role of the stored value is unclear without knowing the struct layout or the
 *   purpose of read_u16_from_struct_array.
 * @end */
void exif_mn_parse_contrast(ExifMakerNoteVisitor *self,int param_2)

{
  uint32_t uVar1;
  uint16_t uVar2;
  
  uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  switch(uVar2) {
  case 0:
    uVar1 = 1;
    break;
  case 1:
    uVar1 = 2;
    break;
  case 2:
    uVar1 = 3;
    break;
  case 3:
    uVar1 = 4;
    break;
  case 4:
    uVar1 = 5;
    break;
  case 5:
    uVar1 = 6;
    break;
  case 6:
    uVar1 = 7;
    break;
  case 7:
    uVar1 = 8;
    break;
  case 8:
    uVar1 = 9;
    break;
  case 9:
    uVar1 = 10;
    break;
  case 10:
    uVar1 = 0xb;
    break;
  case 0xb:
    uVar1 = 0xc;
    break;
  case 0xc:
    uVar1 = 0xd;
    break;
  default:
    uVar1 = 0;
  }
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 0xc) = uVar1;
  return;
}

/* @k10d exif_mn_parse_quality @ 0x1049bb38
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Maps a 0-4 return code from read_u16_from_struct_array to 1-5 (or 0) and writes it to
 *   an object field.
 * summary:
 *   Calls read_u16_from_struct_array with param_2 and 0. Converts the resulting short value
 *   (0-4) to an integer (1-5), defaulting to 0 for other values. Stores this integer at
 *   offset 0x14 of the object pointed to by the pointer at offset 0x10 of param_1. The
 *   specific meaning of the stored value and the object structure is not determinable from
 *   the pseudocode alone.
 * @end */
void exif_mn_parse_quality(ExifMakerNoteVisitor *self,int param_2)

{
  uint32_t uVar1;
  short sVar2;
  
  sVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  if (sVar2 == 0) {
    uVar1 = 1;
  }
  else if (sVar2 == 1) {
    uVar1 = 2;
  }
  else if (sVar2 == 2) {
    uVar1 = 3;
  }
  else if (sVar2 == 3) {
    uVar1 = 4;
  }
  else if (sVar2 == 4) {
    uVar1 = 5;
  }
  else {
    uVar1 = 0;
  }
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 0x14) = uVar1;
  return;
}

/* @k10d exif_mn_parse_white_balance @ 0x1049bb84
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Maps a 0-17 index from a callee to a 1-12 value and stores it in an object field.
 * summary:
 *   Calls read_u16_from_struct_array with param_2 and 0 to obtain an index. Uses a switch
 *   statement to map indices 0-10 and 17 to values 1-11 and 12 respectively, defaulting to
 *   0. Writes the resulting value to the memory location at *(param_1 + 0x10) + 0x1c.
 * @end */
void exif_mn_parse_white_balance(ExifMakerNoteVisitor *self,int param_2)

{
  uint32_t uVar1;
  uint16_t uVar2;
  
  uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  switch(uVar2) {
  case 0:
    uVar1 = 1;
    break;
  case 1:
    uVar1 = 2;
    break;
  case 2:
    uVar1 = 3;
    break;
  case 3:
    uVar1 = 4;
    break;
  case 4:
    uVar1 = 5;
    break;
  case 5:
    uVar1 = 6;
    break;
  case 6:
    uVar1 = 7;
    break;
  case 7:
    uVar1 = 8;
    break;
  case 8:
    uVar1 = 9;
    break;
  case 9:
    uVar1 = 10;
    break;
  case 10:
    uVar1 = 0xb;
    break;
  default:
    uVar1 = 0;
    break;
  case 0x11:
    uVar1 = 0xc;
  }
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 0x1c) = uVar1;
  return;
}

/* @k10d exif_mn_parse_picture_mode @ 0x1049bbe8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes three consecutive helper functions, passing the two input parameters to the
 *   last two.
 * summary:
 *   The function acts as a simple wrapper or dispatcher. It first calls
 *   exif_mn_parse_picture_mode_a with no arguments, then calls exif_mn_parse_picture_mode_b
 *   and exif_mn_parse_picture_mode_c, forwarding param_1 and param_2 to both. It is
 *   called as virtual method slot 4 of class cls_105b5834. No specific camera subsystem
 *   behavior is evident from the pseudocode alone.
 * @end */
void exif_mn_parse_picture_mode(ExifMakerNoteVisitor *self,uint32_t param_2)

{
  exif_mn_parse_picture_mode_a(self, (uint32_t)param_2);
  exif_mn_parse_picture_mode_b(self,param_2);
  exif_mn_parse_picture_mode_c(self,param_2);
  return;
}

/* @k10d exif_mn_parse_picture_mode_a @ 0x1049bc04
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls read_byte_from_struct_offset_104a8c54(param_2,0), adds 1 to the result (or 0 if
 *   >=18), and writes it to *(param_1+0x10)+0x50.
 * summary:
 *   The function invokes read_byte_from_struct_offset_104a8c54 with param_2 and 0, then
 *   maps the returned value v to v+1 for v in [0,17] and 0 otherwise. The resulting value
 *   is stored at offset 0x50 of the object pointed to by the pointer at param_1+0x10. The
 *   specific meaning of the stored value and the object layout is not determinable from the
 *   pseudocode alone.
 * @end */
void exif_mn_parse_picture_mode_a(ExifMakerNoteVisitor *self,int param_2)

{
  uint32_t uVar1;
  uint8_t uVar2;
  
  uVar2 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),0);
  switch(uVar2) {
  case 0:
    uVar1 = 1;
    break;
  case 1:
    uVar1 = 2;
    break;
  case 2:
    uVar1 = 3;
    break;
  case 3:
    uVar1 = 4;
    break;
  case 4:
    uVar1 = 5;
    break;
  case 5:
    uVar1 = 6;
    break;
  case 6:
    uVar1 = 7;
    break;
  case 7:
    uVar1 = 8;
    break;
  case 8:
    uVar1 = 9;
    break;
  case 9:
    uVar1 = 10;
    break;
  case 10:
    uVar1 = 0xb;
    break;
  case 0xb:
    uVar1 = 0xc;
    break;
  case 0xc:
    uVar1 = 0xd;
    break;
  case 0xd:
    uVar1 = 0xe;
    break;
  case 0xe:
    uVar1 = 0xf;
    break;
  case 0xf:
    uVar1 = 0x10;
    break;
  case 0x10:
    uVar1 = 0x11;
    break;
  case 0x11:
    uVar1 = 0x12;
    break;
  default:
    uVar1 = 0;
  }
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 0x50) = uVar1;
  return;
}

/* @k10d exif_mn_parse_picture_mode_b @ 0x1049bc80
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Maps a 0-18 input code to 1-19 and writes the result to an object field at offset 0x54.
 * summary:
 *   Calls read_byte_from_struct_offset_104a8c54 with param_2 and 1 to obtain a value. Uses
 *   a switch statement to increment the result by 1 if it is between 0 and 18, otherwise
 *   sets it to 0. Stores this mapped value into the memory location pointed to by *(param_1
 *   + 0x10) + 0x54. The specific camera subsystem role is not determinable from the
 *   provided pseudocode and unknown callee.
 * @end */
void exif_mn_parse_picture_mode_b(ExifMakerNoteVisitor *self,int param_2)

{
  uint32_t uVar1;
  uint8_t uVar2;
  
  uVar2 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),1);
  switch(uVar2) {
  case 0:
    uVar1 = 1;
    break;
  case 1:
    uVar1 = 2;
    break;
  case 2:
    uVar1 = 3;
    break;
  case 3:
    uVar1 = 4;
    break;
  case 4:
    uVar1 = 5;
    break;
  case 5:
    uVar1 = 6;
    break;
  case 6:
    uVar1 = 7;
    break;
  case 7:
    uVar1 = 8;
    break;
  case 8:
    uVar1 = 9;
    break;
  case 9:
    uVar1 = 10;
    break;
  case 10:
    uVar1 = 0xb;
    break;
  case 0xb:
    uVar1 = 0xc;
    break;
  case 0xc:
    uVar1 = 0xd;
    break;
  case 0xd:
    uVar1 = 0xe;
    break;
  case 0xe:
    uVar1 = 0xf;
    break;
  case 0xf:
    uVar1 = 0x10;
    break;
  case 0x10:
    uVar1 = 0x11;
    break;
  case 0x11:
    uVar1 = 0x12;
    break;
  case 0x12:
    uVar1 = 0x13;
    break;
  default:
    uVar1 = 0;
  }
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 0x54) = uVar1;
  return;
}

/* @k10d exif_mn_parse_picture_mode_c @ 0x1049bd00
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Maps a 2-bit status from a callee into a 0/1/2 code and writes it to an object field.
 * summary:
 *   Calls read_byte_from_struct_offset_104a8c54 with param_2 and 2, then converts the
 *   returned byte: 0 becomes 1, 1 becomes 2, and any other value becomes 0. The resulting
 *   code is stored at offset 0x58 of the object pointed to by *(param_1 + 0x10). The
 *   callee's role is unknown, so the specific subsystem is not determinable.
 * @end */
void exif_mn_parse_picture_mode_c(ExifMakerNoteVisitor *self,int param_2)

{
  uint32_t uVar1;
  char cVar2;
  
  cVar2 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),2);
  if (cVar2 == '\0') {
    uVar1 = 1;
  }
  else if (cVar2 == '\x01') {
    uVar1 = 2;
  }
  else {
    uVar1 = 0;
  }
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 0x58) = uVar1;
  return;
}

/* @k10d exif_mn_parse_flash_mode @ 0x1049bd34
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a status word from a callee, maps the low byte to a 1-12 index, and stores it
 *   plus a bit-8 flag into an object's fields at offsets 0x90 and 0x94.
 * summary:
 *   The function calls read_u16_from_struct_array(param_2, 0) twice. The first call's low
 *   byte is mapped via a switch statement to a value between 1 and 12 (or 0 if >11) and
 *   written to *(param_1+0x10)+0x90. The second call's bit 8 (0x100) is tested to set a
 *   value of 1 or 2 at *(param_1+0x10)+0x94. The specific meaning of the status bits and
 *   the object structure is not determinable from the provided context.
 * @end */
void exif_mn_parse_flash_mode(ExifMakerNoteVisitor *self,int param_2)

{
  uint32_t uVar1;
  ushort uVar2;
  
  uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  switch(uVar2 & 0xff) {
  case 0:
    uVar1 = 1;
    break;
  case 1:
    uVar1 = 2;
    break;
  case 2:
    uVar1 = 3;
    break;
  case 3:
    uVar1 = 4;
    break;
  case 4:
    uVar1 = 5;
    break;
  case 5:
    uVar1 = 6;
    break;
  case 6:
    uVar1 = 7;
    break;
  case 7:
    uVar1 = 8;
    break;
  case 8:
    uVar1 = 9;
    break;
  case 9:
    uVar1 = 10;
    break;
  case 10:
    uVar1 = 0xb;
    break;
  case 0xb:
    uVar1 = 0xc;
    break;
  default:
    uVar1 = 0;
  }
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 0x90) = uVar1;
  uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  uVar1 = 2;
  if ((uVar2 & 0x100) == 0) {
    uVar1 = 1;
  }
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 0x94) = uVar1;
  return;
}

/* @k10d exif_mn_parse_focus_mode @ 0x1049bdba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void exif_mn_parse_focus_mode(ExifMakerNoteVisitor *self,int param_2)

{
  uint32_t uVar1;
  uint16_t uVar2;
  
  uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  switch(uVar2) {
  case 0:
    uVar1 = 1;
    break;
  case 1:
    uVar1 = 2;
    break;
  case 2:
    uVar1 = 3;
    break;
  case 3:
    uVar1 = 4;
    break;
  case 4:
    uVar1 = 5;
    break;
  case 5:
    uVar1 = 6;
    break;
  default:
    uVar1 = 0;
    break;
  case 0x10:
    uVar1 = 7;
    break;
  case 0x11:
    uVar1 = 8;
  }
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 0x6c) = uVar1;
  return;
}

/* @k10d exif_mn_parse_af_point @ 0x1049be0e
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls read_u16_from_struct_array with param_2 and 0, then stores the 16-bit result into
 *   the object field at offset 0x70.
 * summary:
 *   Reads a pointer from param_1+0x10, invokes the unknown callee
 *   read_u16_from_struct_array(param_2, 0), and writes the returned ushort into the memory
 *   location pointed to by that pointer plus 0x70. The callee's role is unknown, so the
 *   specific data being stored cannot be determined. This function is called as virtual
 *   method slot 4 of class cls_105b5834.
 * @end */
void exif_mn_parse_af_point(ExifMakerNoteVisitor *self,int param_2)

{
  ushort uVar1;
  int iVar2;
  
  iVar2 = (int)(uintptr_t)self->photo_info;
  uVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  *(uint *)(iVar2 + 0x70) = (uint)uVar1;
  return;
}

/* @k10d exif_mn_parse_drive_mode @ 0x1049be2c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls four sequential helper functions, passing the two input parameters to the last
 *   three.
 * summary:
 *   The function acts as a simple dispatcher or sequence wrapper. It first calls
 *   exif_mn_parse_drive_mode_a with no arguments, then calls
 *   exif_mn_parse_drive_mode_b, exif_mn_parse_drive_mode_c, and
 *   exif_mn_parse_drive_mode_d in order, each receiving param_1 and param_2. It is
 *   invoked as virtual method slot 4 of class cls_105b5834. No specific camera subsystem
 *   behavior is evident from the pseudocode alone.
 * @end */
void exif_mn_parse_drive_mode(ExifMakerNoteVisitor *self,uint32_t param_2)

{
  exif_mn_parse_drive_mode_a(self, (uint32_t)param_2);
  exif_mn_parse_drive_mode_b(self,param_2);
  exif_mn_parse_drive_mode_c(self,param_2);
  exif_mn_parse_drive_mode_d(self,param_2);
  return;
}

/* @k10d exif_mn_parse_drive_mode_a @ 0x1049be4e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void exif_mn_parse_drive_mode_a(ExifMakerNoteVisitor *self,int param_2)

{
  uint32_t uVar1;
  char cVar2;
  
  cVar2 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),0);
  if (cVar2 == '\0') {
    uVar1 = 1;
  }
  else if (cVar2 == '\x01') {
    uVar1 = 2;
  }
  else {
    uVar1 = 0;
  }
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 0x5c) = uVar1;
  return;
}

/* @k10d exif_mn_parse_drive_mode_b @ 0x1049be82
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Maps a 0-2 status byte from a callee into a 1-3 code and writes it to an object field.
 * summary:
 *   Calls read_byte_from_struct_offset_104a8c54 with param_2 and 1, then converts the
 *   returned byte (0,1,2) to an integer (1,2,3) or 0 for other values. The result is stored
 *   at offset 0x60 of the object pointed to by the pointer at param_1+0x10. The specific
 *   camera subsystem role is not determinable from the pseudocode alone.
 * @end */
void exif_mn_parse_drive_mode_b(ExifMakerNoteVisitor *self,int param_2)

{
  uint32_t uVar1;
  char cVar2;
  
  cVar2 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),1);
  if (cVar2 == '\0') {
    uVar1 = 1;
  }
  else if (cVar2 == '\x01') {
    uVar1 = 2;
  }
  else if (cVar2 == '\x02') {
    uVar1 = 3;
  }
  else {
    uVar1 = 0;
  }
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 0x60) = uVar1;
  return;
}

/* @k10d exif_mn_parse_drive_mode_c @ 0x1049bebe
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Maps a 0-3 status code from a callee into a 1-4 value and stores it in an object field.
 * summary:
 *   Calls read_byte_from_struct_offset_104a8c54 with param_2 and 2 to retrieve a small
 *   integer status. The result is mapped: 0->1, 1->2, 2->3, 3->4, otherwise 0. This mapped
 *   value is written to offset 100 (0x64) of the object pointed to by the pointer at
 *   param_1+0x10. The specific camera subsystem or meaning of the status code is not
 *   determinable from the provided pseudocode and unknown callee.
 * @end */
void exif_mn_parse_drive_mode_c(ExifMakerNoteVisitor *self,int param_2)

{
  uint32_t uVar1;
  char cVar2;
  
  cVar2 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),2);
  if (cVar2 == '\0') {
    uVar1 = 1;
  }
  else if (cVar2 == '\x01') {
    uVar1 = 2;
  }
  else if (cVar2 == '\x02') {
    uVar1 = 3;
  }
  else if (cVar2 == '\x03') {
    uVar1 = 4;
  }
  else {
    uVar1 = 0;
  }
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 100) = uVar1;
  return;
}

/* @k10d exif_mn_parse_drive_mode_d @ 0x1049bf02
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Maps a 3-bit status from read_byte_from_struct_offset_104a8c54 to 0/1/2 and writes it
 *   to an object field.
 * summary:
 *   Calls read_byte_from_struct_offset_104a8c54 with param_2 and 3, then converts the
 *   returned byte to an integer: 0 becomes 1, 1 becomes 2, and any other value becomes 0.
 *   The result is stored at offset 0x68 of the object pointed to by the pointer at
 *   param_1+0x10. The callee read_byte_from_struct_offset_104a8c54 is not named, so the
 *   specific subsystem role is not determinable.
 * @end */
void exif_mn_parse_drive_mode_d(ExifMakerNoteVisitor *self,int param_2)

{
  uint32_t uVar1;
  char cVar2;
  
  cVar2 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),3);
  if (cVar2 == '\0') {
    uVar1 = 1;
  }
  else if (cVar2 == '\x01') {
    uVar1 = 2;
  }
  else {
    uVar1 = 0;
  }
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 0x68) = uVar1;
  return;
}

/* @k10d exif_mn_parse_color_space @ 0x1049bf36
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Maps a 2-bit status from a helper call into a 0/1/2 code and stores it in an object
 *   field.
 * summary:
 *   Calls read_u16_from_struct_array with param_2 and 0. If the result is 0, stores 1; if
 *   1, stores 2; otherwise stores 0. The value is written to the memory location at
 *   (*(param_1 + 0x10) + 0x18). The function acts as a virtual method (slot 4) for an
 *   object, updating a specific state field based on the helper's return value.
 * @end */
void exif_mn_parse_color_space(ExifMakerNoteVisitor *self,int param_2)

{
  uint32_t uVar1;
  short sVar2;
  
  sVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  if (sVar2 == 0) {
    uVar1 = 1;
  }
  else if (sVar2 == 1) {
    uVar1 = 2;
  }
  else {
    uVar1 = 0;
  }
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 0x18) = uVar1;
  return;
}

/* @k10d exif_mn_parse_preview_borders @ 0x1049bf6a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads four values from a source object based on a type field and updates offset fields
 *   in a destination object.
 * summary:
 *   The function checks a 16-bit field at offset 2 of param_2. If it is 1, it calls
 *   read_byte_from_struct_offset_104a8c54 four times with indices 0-3 to get byte values.
 *   If it is 3, it calls read_u16_from_struct_array four times to get 16-bit values. It
 *   then writes these values to offsets 0xc, 0x8, and 0x14 of the object pointed to by
 *   *(param_1 + 0x14), calculating differences from base pointers stored at offsets 4 and
 *   0. The specific role of the data (e.g., image buffer, sensor data) is not determinable
 *   from the pseudocode alone.
 * @end */
void exif_mn_parse_preview_borders(ExifMakerNoteVisitor *self,int param_2)

{
  uint uVar1;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  uint uVar10;
  uint uVar11;
  uint uStack_c;
  
  uVar11 = 0;
  uStack_c = 0;
  uVar1 = 0;
  uVar10 = 0;
  if (*(short *)(param_2 + 2) == 1) {
    bVar6 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),0);
    bVar7 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),1);
    bVar8 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),2);
    bVar9 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),3);
    uVar1 = (uint)bVar9;
    uVar10 = (uint)bVar8;
    uVar11 = (uint)bVar6;
    uStack_c = (uint)bVar7;
  }
  else if (*(short *)(param_2 + 2) == 3) {
    uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
    uVar3 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),1);
    uVar4 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),2);
    uVar5 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),3);
    uVar1 = (uint)uVar5;
    uVar10 = (uint)uVar4;
    uVar11 = (uint)uVar2;
    uStack_c = (uint)uVar3;
  }
  *(uint *)((int)(uintptr_t)self->thumb_subimage + 0xc) = uVar11;
  *(uint *)((int)(uintptr_t)self->thumb_subimage + 0x14) =
       *(int *)((int)(uintptr_t)self->thumb_subimage + 4) - (uVar11 + uStack_c);
  *(uint *)((int)(uintptr_t)self->thumb_subimage + 8) = uVar10;
  ((int *)self->thumb_subimage)[4] = (*(int *)self->thumb_subimage) - (uVar10 + uVar1);
  return;
}

/* @k10d exif_mn_parse_lens_type @ 0x1049c038
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads three byte values from a source object and stores them into a target object's
 *   fields at offsets 0x74 and 0x78.
 * summary:
 *   The function calls read_byte_from_struct_offset_104a8c54 three times with indices 0, 2,
 *   and 1 to retrieve byte values from param_2. The value from index 0 is incremented by 1
 *   (mapping 0-8 to 1-9) and stored at offset 0x74 of the object pointed to by *(param_1 +
 *   0x10). The values from indices 2 and 1 are packed into a 16-bit integer and stored at
 *   offset 0x78 of the same object. This appears to be a state synchronization or copy
 *   operation between two object instances.
 * @end */
void exif_mn_parse_lens_type(ExifMakerNoteVisitor *self,int param_2)

{
  uint8_t uVar1;
  uint8_t uVar2;
  uint32_t uVar3;
  int iVar4;
  
  uVar1 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),0);
  uVar3 = 0;
  switch(uVar1) {
  case 0:
    uVar3 = 1;
    break;
  case 1:
    uVar3 = 2;
    break;
  case 2:
    uVar3 = 3;
    break;
  case 3:
    uVar3 = 4;
    break;
  case 4:
    uVar3 = 5;
    break;
  case 5:
    uVar3 = 6;
    break;
  case 6:
    uVar3 = 7;
    break;
  case 7:
    uVar3 = 8;
    break;
  case 8:
    uVar3 = 9;
  default:
    break;
  }
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 0x74) = uVar3;
  iVar4 = (int)(uintptr_t)self->photo_info;
  uVar1 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),2);
  uVar2 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),1);
  *(uint *)(iVar4 + 0x78) = (uint)CONCAT11(uVar1,uVar2);
  return;
}

/* @k10d exif_mn_parse_exposure_mode @ 0x1049c0b4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Maps raw exposure mode and sub-mode codes from a lens/body struct into sequential
 *   indices stored in an app state struct.
 * summary:
 *   Calls read_u16_from_struct_array to retrieve raw mode values (indices 0 and 1) from
 *   param_2. Translates these raw values (including APEX modes 0-7, bulb/flash 0x100-0x103,
 *   and sub-modes) into sequential 1-based indices. Writes the mapped primary mode to
 *   offset 0x84 and conditional sub-modes to offsets 0x88 and 0x8c of the struct pointed to
 *   by *(param_1 + 0x10).
 * @end */
void exif_mn_parse_exposure_mode(ExifMakerNoteVisitor *self,int param_2)

{
  ushort uVar2;
  int iVar1;
  ushort uVar3;
  uint32_t uVar4;
  
  uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  uVar4 = 0;
  if (uVar2 == 8) {
    uVar4 = 9;
  }
  else if (uVar2 < 9) {
    if (uVar2 == 3) {
      uVar4 = 4;
    }
    else if (uVar2 < 4) {
      if (uVar2 == 0) {
        uVar4 = 1;
      }
      else if (uVar2 == 1) {
        uVar4 = 2;
      }
      else if (uVar2 == 2) {
        uVar4 = 3;
      }
    }
    else if (uVar2 == 4) {
      uVar4 = 5;
    }
    else if (uVar2 == 5) {
      uVar4 = 6;
    }
    else if (uVar2 == 6) {
      uVar4 = 7;
    }
    else if (uVar2 == 7) {
      uVar4 = 8;
    }
  }
  else if (uVar2 == 0xc) {
    uVar4 = 0xd;
  }
  else if (uVar2 < 0xd) {
    if (uVar2 == 9) {
      uVar4 = 10;
    }
    else if (uVar2 == 10) {
      uVar4 = 0xb;
    }
    else if (uVar2 == 0xb) {
      uVar4 = 0xc;
    }
  }
  else if (uVar2 == 0x100) {
    uVar4 = 0xe;
  }
  else if (uVar2 == 0x101) {
    uVar4 = 0xf;
  }
  else if (uVar2 == 0x102) {
    uVar4 = 0x10;
  }
  else if (uVar2 == 0x103) {
    uVar4 = 0x11;
  }
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 0x84) = uVar4;
  if (*(int *)(param_2 + 4) == 2) {
    uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),1);
    iVar1 = (int)(uint)uVar2 >> 8;
    uVar4 = 0;
    if (iVar1 == 1) {
      uVar4 = 2;
    }
    else if (iVar1 == 2) {
      uVar4 = 3;
    }
    else if (iVar1 == 3) {
      uVar4 = 4;
    }
    else if (iVar1 == 4) {
      uVar4 = 5;
    }
    else if (iVar1 == 5) {
      uVar4 = 6;
    }
    *(uint32_t *)((int)(uintptr_t)self->photo_info + 0x88) = uVar4;
    uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),1);
    uVar3 = uVar2 & 0xff;
    uVar4 = 0;
    if ((uVar2 & 0xff) == 0) {
      uVar4 = 1;
    }
    else if (uVar3 == 1) {
      uVar4 = 2;
    }
    else if (uVar3 == 2) {
      uVar4 = 3;
    }
    else if (uVar3 == 3) {
      uVar4 = 4;
    }
    *(uint32_t *)((int)(uintptr_t)self->photo_info + 0x8c) = uVar4;
  }
  return;
}

/* @k10d exif_mn_parse_tag_004d @ 0x1049c210
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void exif_mn_parse_tag_004d(ExifMakerNoteVisitor *self,void *param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = (int)(uintptr_t)self->photo_info;
  uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_2),0);
  *(uint32_t *)(iVar2 + 0x98) = uVar1;
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 0x9c) = 0x100;
  return;
}

/* @k10d exif_mn_parse_image_tone @ 0x1049c23c
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls read_u16_from_struct_array with param_2 and 0, maps the short result to 0/1/2,
 *   and stores it at offset 4 of the object pointed to by *(param_1+0x10).
 * summary:
 *   The function invokes read_u16_from_struct_array(param_2, 0) and interprets the returned
 *   short as a small enum: 0 maps to 1, 1 maps to 2, and any other value maps to 0. The
 *   resulting 32-bit value is written to *(int *)(param_1 + 0x10) + 4. No other side
 *   effects or camera-specific registers are touched in this snippet.
 * @end */
void exif_mn_parse_image_tone(ExifMakerNoteVisitor *self,int param_2)

{
  short sVar1;
  uint32_t uVar2;
  
  sVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  uVar2 = 0;
  if (sVar1 == 0) {
    uVar2 = 1;
  }
  else if (sVar1 == 1) {
    uVar2 = 2;
  }
  *(uint32_t *)((int)(uintptr_t)self->photo_info + 4) = uVar2;
  return;
}

/* @k10d exif_mn_parse_tag_0050 @ 0x1049c270
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void exif_mn_parse_tag_0050(ExifMakerNoteVisitor *self,int param_2)

{
  ushort uVar1;
  
  uVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  if (uVar1 != 0) {
    *(uint *)((int)(uintptr_t)self->photo_info + 0x28) = (uVar1 ^ 0xffff) - 0x3039;
  }
  return;
}

/* @k10d exif_mn_parse_tag_0222 @ 0x1049c2a2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads two byte values from param_2 via a helper and stores them into an object pointed
 *   to by param_1+0x10.
 * summary:
 *   The function dereferences param_1+0x10 to get a base pointer, then calls
 *   read_byte_from_struct_offset_104a8c54 with param_2 and indices 0x10 and 0x11. The
 *   returned byte values are stored at offsets 0x20 and 0x24 of the base pointer. The role
 *   of read_byte_from_struct_offset_104a8c54 is unknown, so the specific data being copied
 *   cannot be determined.
 * @end */
void exif_mn_parse_tag_0222(ExifMakerNoteVisitor *self,int param_2)

{
  signed char cVar1;
  int iVar2;
  
  iVar2 = (int)(uintptr_t)self->photo_info;
  cVar1 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),0x10);
  *(int *)(iVar2 + 0x20) = (int)cVar1;
  iVar2 = (int)(uintptr_t)self->photo_info;
  cVar1 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),0x11);
  *(int *)(iVar2 + 0x24) = (int)cVar1;
  return;
}
