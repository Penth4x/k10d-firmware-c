/* ExifTagVisitorBase (cls_105b57dc) + ExifMakerNoteVisitor (cls_105b5834) — 8 methods in Unit 204. */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_makernote_visitor.h"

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
    reset_vtable_and_free_if_flagged_104cee74(&self->image_rec, 0);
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
  uint32_t ctx = (uint32_t)(uintptr_t)self;
  uint32_t tag_arg = (uint32_t)(uintptr_t)tag_entry;

  if (ifd_id != 4) {
    return 0;
  }
  switch (*tag_entry) {
  case 0x0002: store_two_word_values(ctx, tag_arg); break;
  case 0x0003: store_result_at_offset_0x18(ctx, tag_entry); break;
  case 0x0004: store_adjusted_value(ctx, tag_entry); break;
  case 0x0008: store_mapped_index_value_1049bb38(ctx, tag_arg); break;
  case 0x000c: store_status_flags_to_object(ctx, tag_arg); break;
  case 0x000d: map_mode_code_to_index_1049bdba(ctx, tag_arg); break;
  case 0x000e: store_query_result_at_offset_0x70(ctx, tag_arg); break;
  case 0x0018: map_exposure_mode_codes(ctx, tag_arg); break;
  case 0x0019: store_mapped_index_value_1049bb84(ctx, tag_arg); break;
  case 0x001f: store_mapped_index_value_1049ba08(ctx, tag_arg); break;
  case 0x0020: store_mapped_index_in_struct(ctx, tag_arg); break;
  case 0x0021: store_mapped_index_value_1049ba6e(ctx, tag_arg); break;
  case 0x0033: call_three_unnamed_helpers_1049bbe8(ctx, tag_arg); break;
  case 0x0034: dispatch_four_substeps(ctx, tag_arg); break;
  case 0x0037: store_mapped_status_code_1049bf36(ctx, tag_arg); break;
  case 0x003e: update_pointer_offsets_from_source(ctx, tag_arg); break;
  case 0x003f: store_three_byte_flags(ctx, tag_arg); break;
  case 0x004d: store_result_at_offset_0x98(ctx, tag_entry); break;
  case 0x004f: store_query_result_as_enum(ctx, tag_arg); break;
  case 0x0050: write_inverted_value_to_struct_field(ctx, tag_arg); break;
  case 0x0222: store_two_byte_values_from_source(ctx, tag_arg); break;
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
