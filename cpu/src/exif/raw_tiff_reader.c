/* ---------------------------------------------------------------------------
 * raw_tiff_reader.c — RawTiffReader (vtable 0x105b5694 @+0x10, 0x58 bytes: derives ExifImageReaderBase; reads PEF/DNG TIFF & 4 sub-images), 17 functions (Unit 203)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_entry_init_239.h"
#include "ae_param_mgr.h"
#include "exif_subifd_tag_entry.h"
#include "exif_ifd_table.h"
#include "tiff_byte_order_util.h"
#include "tiff_header_reader.h"
#include "exif_image_reader_base.h"
#include "exif_photo_info.h"
#include "raw_tiff_reader.h"
#include "imaging_ctx_ops.h"

/* @k10d raw_tiff_reader_new @ 0x10499a2e
 * name: verified (structural evidence: heap_alloc(0x58) when NULL; stores vtable 0x105b5694; returns param_1)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5694 (vtable 0x105b5694, 0x58 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x58) when NULL; stores vtable 0x105b5694; returns param_1
 * @end */
RawTiffReader *raw_tiff_reader_new(RawTiffReader *self)

{
  if ((self != (RawTiffReader *)0x0) ||
     (self = (RawTiffReader *)heap_alloc((void *)sizeof(RawTiffReader)), self != (RawTiffReader *)0x0)) {
    exif_image_reader_base_new(&self->base);
    self->base.vtable = 0x105b5694/*ROM*/;
    cls_105d677c_new(&self->tiff_io);
    tiff_header_reader_new((TiffHeaderReader *)(uintptr_t)(&self->ifd_walker));
    self->tag_parser = (void *)0x0;
    self->makernote_codec_hdr = (void *)0x0;
    self->makernote_codec_full = (void *)0x0;
    self->makernote_visitor = (void *)0x0;
    self->makernote_extra_visitor = (void *)0x0;
    self->active_subimage = -1;
  }
  return self;
}

/* @k10d raw_tiff_reader_delete @ 0x10499a9a
 * name: verified (structural evidence: stores vtable 0x105b5694 to *this; heap_free(this) under (param_2 & 1))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5694 (vtable 0x105b5694): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5694 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void raw_tiff_reader_delete(RawTiffReader *self, uint flags)

{
  if (self != (RawTiffReader *)0x0) {
    self->base.vtable = 0x105b5694/*ROM*/;
    tiff_header_reader_delete((TiffHeaderReader *)(uintptr_t)(&self->ifd_walker), 2);
    cls_105d677c_delete(&self->tiff_io, 2);
    exif_image_reader_base_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d raw_tiff_reader_reset_state @ 0x10499aee
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 203_event_dispatcher (address-natural: after raw_tiff_reader_delete 0x10499a9a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t raw_tiff_reader_reset_state(RawTiffReader *self)

{
  self->base.chunk_size = 0x100000;
  return 1;
}

/* @k10d raw_tiff_reader_stub_true @ 0x10499afc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 203_event_dispatcher (address-natural: after raw_tiff_reader_delete 0x10499a9a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t raw_tiff_reader_stub_true(void)

{
  return 1;
}

/* @k10d raw_tiff_reader_stub_noop @ 0x10499b00
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 203_event_dispatcher (address-natural: after raw_tiff_reader_delete 0x10499a9a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t raw_tiff_reader_stub_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d raw_tiff_reader_read_image @ 0x10499b02
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Stores a mode ID and dispatches to a handler based on the value at offset 4 of the mode
 *   object.
 * summary:
 *   Writes param_2 to param_1[1] and reads a type field from the object pointed to by
 *   param_1[1]. It branches on this type: cases 0/1 call exif_image_rec_is_subimage_valid then
 *   exif_image_reader_base_read_direct; cases 2/3 call exif_image_rec_is_subimage_valid then
 *   exif_image_reader_base_read_chunked; cases -1/-2 allocate a new object via
 *   cls_105b9724_new and invoke a virtual method on param_1[4]. Returns a status or boolean
 *   result.
 * @end */
uint raw_tiff_reader_read_image(RawTiffReader *self, ExifImageRecord *record)

{
  int iVar1;
  char cVar2;
  bool bVar3;
  uint uVar4;
  
  self->base.record = record;
  iVar1 = exif_image_reader_base_is_ready(&self->base);
  uVar4 = 0;
  if (iVar1 != 0) {
    iVar1 = (int)self->base.record->header[1];
    self->active_subimage = iVar1;
    switch(iVar1) {
    case 0:
    case 1:
      cVar2 = exif_image_rec_is_subimage_valid(self->base.record, iVar1);
      if (cVar2 != '\0') {
        uVar4 = exif_image_reader_base_read_direct(&self->base, self->active_subimage);
      }
      break;
    case 2:
    case 3:
      cVar2 = exif_image_rec_is_subimage_valid(self->base.record, iVar1);
      if (cVar2 != '\0') {
        bVar3 = exif_image_reader_base_read_chunked(&self->base, self->active_subimage);
        uVar4 = (uint)bVar3;
      }
      break;
    case -2:
    case -1:
      iVar1 = cls_105b9724_new((cls_105b9724 *)0x0);
      uVar4 = raw_tiff_reader_parse_tiff(self, iVar1);
      (((vtbl_entry*)(self->base.vtable))[7].fn)
                ((int)(uintptr_t)self + (int)((vtbl_entry*)(self->base.vtable))[7].adj, iVar1);
    default:
      break;
    }
  }
  return uVar4;
}

/* @k10d raw_tiff_reader_parse_header @ 0x10499bb0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * @end */
int raw_tiff_reader_parse_header(RawTiffReader *self, ExifImageRecord *record)

{
  int iVar1;
  int iVar2;
  
  self->active_subimage = -2;
  self->base.record = record;
  iVar2 = 0;
  iVar1 = exif_image_reader_base_is_ready(&self->base);
  if (iVar1 != 0) {
    iVar2 = cls_105b9724_new((cls_105b9724 *)0x0);
    iVar1 = raw_tiff_reader_parse_tiff(self, iVar2);
    if (iVar1 == 0) {
      if (iVar2 != 0) {
        (((vtbl_entry*)(*(int *)(iVar2 + 4)))[1].fn)(*(short *)(*(int *)(iVar2 + 4) + 8) + iVar2,3);
      }
      iVar2 = 0;
    }
  }
  return iVar2;
}

/* @k10d raw_tiff_reader_read_stream @ 0x10499c06
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * @end */
void raw_tiff_reader_read_stream(RawTiffReader *self, int param_2)

{
  int *piVar1;
  int iVar2;
  
  tiff_header_reader_free_tree((TiffHeaderReader *)(uintptr_t)(&self->ifd_walker), *(uint32_t *)(param_2 + 8));
  piVar1 = (int *)(self->active_subimage != -1 ? self->makernote_codec_hdr : self->makernote_codec_full);
  iVar2 = *piVar1;
  (((vtbl_entry*)(iVar2))[3].fn)
            ((int)((vtbl_entry*)(iVar2))[3].adj + (int)piVar1,*(uint32_t *)(param_2 + 0xc));
  if (param_2 != 0) {
    (((vtbl_entry*)(*(int *)(param_2 + 4)))[1].fn)(*(short *)(*(int *)(param_2 + 4) + 8) + param_2,3);
  }
  return;
}

/* @k10d raw_tiff_reader_validate_subimages @ 0x10499c5e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Invokes four sequential helper functions with the same parameter and returns 1.
 * summary:
 *   The function takes a single integer argument and passes it unchanged to four callees
 *   (raw_tiff_reader_check_subimage0, raw_tiff_reader_check_subimage1,
 *   raw_tiff_reader_check_subimage2, raw_tiff_reader_check_subimage3) in order. It
 *   then returns the constant value 1. No other operations or side effects are visible in
 *   the pseudocode.
 * @end */
uint32_t raw_tiff_reader_validate_subimages(RawTiffReader *self)

{
  raw_tiff_reader_check_subimage0(self);
  raw_tiff_reader_check_subimage1(self);
  raw_tiff_reader_check_subimage2(self);
  raw_tiff_reader_check_subimage3(self);
  return 1;
}

/* @k10d raw_tiff_reader_check_subimage0 @ 0x10499c7a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Retrieves an object via a helper, checks three fields, and conditionally sets a status
 *   flag.
 * summary:
 *   Calls exif_image_rec_get_subimage with a pointer offset and constant 2 to obtain a
 *   structure pointer. Checks if offsets 0x30 and 0x18 are non-zero and offset 0x1c equals
 *   1. If conditions are met, writes 0xffffffff to offset 0x20, 1 to offset 0x28, and 1 to
 *   offset 0x34. Returns the value at offset 0x34.
 * @end */
uint8_t raw_tiff_reader_check_subimage0(RawTiffReader *self)

{
  int iVar1;
  
  iVar1 = (int)(uintptr_t)exif_image_rec_get_subimage(self->base.record, 2);
  if (((*(int *)(iVar1 + 0x30) != 0) && (*(int *)(iVar1 + 0x18) != 0)) &&
     (*(int *)(iVar1 + 0x1c) == 1)) {
    *(uint32_t *)(iVar1 + 0x20) = 0xffffffff;
    *(uint32_t *)(iVar1 + 0x28) = 1;
    *(uint8_t *)(iVar1 + 0x34) = 1;
  }
  return *(uint8_t *)(iVar1 + 0x34);
}

/* @k10d raw_tiff_reader_check_subimage1 @ 0x10499cbc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * @end */
uint8_t raw_tiff_reader_check_subimage1(RawTiffReader *self)

{
  int *piVar1;
  
  piVar1 = (int *)exif_image_rec_get_subimage(self->base.record, 1);
  if ((((*piVar1 != 0) && (piVar1[1] != 0)) && (piVar1[0xc] != 0)) && (piVar1[6] != 0)) {
    piVar1[7] = 1;
    piVar1[8] = -1;
    piVar1[10] = 1;
    *(uint8_t *)(piVar1 + 0xd) = 1;
  }
  return *(uint8_t *)(piVar1 + 0xd);
}

/* @k10d raw_tiff_reader_check_subimage2 @ 0x10499d0a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * @end */
uint8_t raw_tiff_reader_check_subimage2(RawTiffReader *self)

{
  uint32_t *puVar1;
  
  puVar1 = (uint32_t *)exif_image_rec_get_subimage(self->base.record, 0);
  if (((puVar1[0xc] != 0) && (puVar1[6] != 0)) && (puVar1[7] == 1)) {
    *puVar1 = 0xa0;
    puVar1[1] = 0x78;
    puVar1[8] = 0xffffffff;
    puVar1[10] = 1;
    *(uint8_t *)(puVar1 + 0xd) = 1;
  }
  return *(uint8_t *)(puVar1 + 0xd);
}

/* @k10d raw_tiff_reader_check_subimage3 @ 0x10499d56
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Retrieves a struct via a helper, validates several fields, and sets/returns a flag at
 *   offset 0x34.
 * summary:
 *   Calls exif_image_rec_get_subimage with a value from param_1+4 and the constant 3 to
 *   obtain a pointer to a data structure. It checks if fields at offsets 0x0, 0x4, 0x30,
 *   0x18, 0x1c, 0x20, and 0x28 meet specific non-zero or value conditions (e.g., field at
 *   0x20 equals 3, field at 0x28 equals 1). If all conditions are met, it sets the byte at
 *   offset 0x34 to 1. Finally, it returns the current value of the byte at offset 0x34.
 * @end */
uint8_t raw_tiff_reader_check_subimage3(RawTiffReader *self)

{
  int *piVar1;
  
  piVar1 = (int *)exif_image_rec_get_subimage(self->base.record, 3);
  if ((((*piVar1 != 0) && (piVar1[1] != 0)) && (piVar1[0xc] != 0)) &&
     (((piVar1[6] != 0 && (piVar1[7] != -1)) && ((piVar1[8] == 3 && (piVar1[10] == 1)))))) {
    *(uint8_t *)(piVar1 + 0xd) = 1;
  }
  return *(uint8_t *)(piVar1 + 0xd);
}

/* @k10d raw_tiff_reader_parse_tiff @ 0x10499daa
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Validates an object, copies a byte field, invokes a callback, and conditionally calls a
 *   finalizer.
 * summary:
 *   The function first calls raw_tiff_reader_parse_tiff_header to check a condition on
 *   param_1. If valid, it clears a field at offset 0x14 in param_2, copies a byte from
 *   param_1+0x14 to param_2+0x10 via read_byte_at_offset_0x20_1051b650, and calls
 *   exif_image_rec_reset with a pointer from param_1+4. It then calls
 *   raw_tiff_reader_walk_ifds; if that succeeds, it calls
 *   raw_tiff_reader_validate_subimages and returns its result. The specific subsystem is not
 *   identifiable from the provided callees.
 * @end */
uint32_t raw_tiff_reader_parse_tiff(RawTiffReader *self, int param_2)

{
  int iVar1;
  uint8_t uVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  iVar1 = raw_tiff_reader_parse_tiff_header(self);
  if (iVar1 != 0) {
    *(uint32_t *)(param_2 + 0x14) = 0;
    uVar2 = read_byte_at_offset_0x20_1051b650(&self->tiff_io);
    *(uint8_t *)(param_2 + 0x10) = uVar2;
    exif_image_rec_reset(self->base.record);
    iVar1 = raw_tiff_reader_walk_ifds(self, param_2);
    if (iVar1 != 0) {
      uVar3 = raw_tiff_reader_validate_subimages(self);
    }
  }
  return uVar3;
}

/* @k10d raw_tiff_reader_walk_ifds @ 0x10499df4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Allocates a resource via tiff_header_reader_read_ifd0, stores the handle in param_2,
 *   and binds it to param_1 if successful.
 * summary:
 *   The function calls get_or_create_singleton_object_10516ff2 to obtain a parameter, then
 *   calls tiff_header_reader_read_ifd0 with offsets from param_1. If the result is non-
 *   zero, it stores the result at param_2+8, copies a pointer from param_1+4 to
 *   param_1+0x40, and calls traverse_tree_with_virtual_handlers. If that also succeeds, it
 *   calls raw_tiff_reader_parse_makernote. The return value is the result of
 *   traverse_tree_with_virtual_handlers or 0.
 * @end */
int raw_tiff_reader_walk_ifds(RawTiffReader *self, int param_2)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = (uint32_t)(uintptr_t)exif_pef_factory_get_instance();
  iVar2 = tiff_header_reader_read_ifd0((TiffHeaderReader *)(uintptr_t)((char *)&self->ifd_walker), (int *)&self->tiff_io, uVar1);
  iVar3 = 0;
  if (iVar2 != 0) {
    *(int *)(param_2 + 8) = iVar2;
    *(ExifImageRecord **)self->tag_parser = self->base.record;
    iVar3 = traverse_tree_with_virtual_handlers((uint32_t)(uintptr_t)self->tag_parser, iVar2, 0, 0);
    if (iVar3 != 0) {
      raw_tiff_reader_parse_makernote(self, param_2, iVar2);
    }
  }
  return iVar3;
}

/* @k10d raw_tiff_reader_parse_makernote @ 0x10499e5e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Resolves two object pointers via helper calls and invokes virtual methods on them in
 *   sequence.
 * summary:
 *   The function calls find_entry_by_ushort_key twice with different constants (0x8769 and
 *   0x927c) to obtain object pointers. It then performs virtual calls (slot 2) on these
 *   objects, passing arguments derived from param_1 and the first result. A third virtual
 *   call is made conditionally if a specific field in param_1 is non-zero. The return value
 *   is the result of the last virtual call executed.
 * @end */
uint32_t raw_tiff_reader_parse_makernote(RawTiffReader *self, int param_2, uint32_t param_3)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  int iVar4;
  int iVar5;
  int *codec;
  
  iVar1 = (uint32_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)(param_3), 0x8769));
  uVar3 = 1;
  if (iVar1 != 0) {
    uVar2 = exif_subifd_tag_entry_get_subifd((ExifSubIfdTagEntry *)(uintptr_t)(iVar1), 0);
    iVar1 = (uint32_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)(uVar2), 0x927c));
    if (iVar1 != 0) {
      codec = (int *)(self->active_subimage != -1 ? self->makernote_codec_hdr : self->makernote_codec_full);
      iVar4 = *codec;
      iVar1 = (((vtbl_entry*)(iVar4))[2].fn)
                        ((int)((vtbl_entry*)(iVar4))[2].adj + (int)codec,
                         *(uint32_t *)(iVar1 + 8), (int)(uintptr_t)&self->tiff_io);
      if (iVar1 != 0) {
        *(int *)(param_2 + 0xc) = iVar1;
        iVar5 = *(int *)self->makernote_visitor;
        uVar3 = (((vtbl_entry*)(iVar5))[2].fn)
                          ((int)(uintptr_t)self->makernote_visitor + (int)((vtbl_entry*)(iVar5))[2].adj, iVar1,
                           (uint32_t)(uintptr_t)self->base.record);
        if (self->base.record->tail[0] != 0) {
          iVar5 = *(int *)self->makernote_extra_visitor;
          uVar3 = (((vtbl_entry*)(iVar5))[2].fn)
                            ((int)(uintptr_t)self->makernote_extra_visitor + (int)((vtbl_entry*)(iVar5))[2].adj, iVar1,
                             (uint32_t)(uintptr_t)self->base.record);
        }
      }
    }
  }
  return uVar3;
}

/* @k10d raw_tiff_reader_parse_tiff_header @ 0x10499f16
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Dispatches an event object by calling virtual methods and updating state based on a
 *   status check.
 * summary:
 *   The function takes an object pointer, extracts a value from offset 4, and calls virtual
 *   slots 6 and 4 on a sub-object at offset 8. If the second virtual call returns non-zero,
 *   it initializes a structure at offset 0x14, copies fields, calls
 *   tiff_byte_order_util_get_instance and tiff_byte_order_util_decode to check a status, and
 *   updates the structure's state via set_byte_at_offset_0x20_1051b64a. The specific
 *   subsystem is not identifiable from the provided callees.
 * @end */
uint32_t raw_tiff_reader_parse_tiff_header(RawTiffReader *self)

{
  uint8_t uVar1;
  uint32_t uVar2;
  cls_105d677c *pcVar3;
  uint32_t uVar4;
  int iVar5;
  uint8_t auStack_a [2];
  
  uVar2 = 0;
  uVar4 = *(uint32_t *)(uintptr_t)self->base.record->header[0];
  iVar5 = *(int *)self->base.file_io;
  (((vtbl_entry*)(iVar5))[6].fn)((int)(uintptr_t)self->base.file_io + (int)((vtbl_entry*)(iVar5))[6].adj,uVar4,0,0)
  ;
  iVar5 = *(int *)self->base.file_io;
  iVar5 = (((vtbl_entry*)(iVar5))[4].fn)
                    ((int)(uintptr_t)self->base.file_io + (int)((vtbl_entry*)(iVar5))[4].adj,uVar4,auStack_a,2);
  if (iVar5 != 0) {
    iVar5 = *(int *)self->base.file_io;
    (((vtbl_entry*)(iVar5))[6].fn)
              ((int)(uintptr_t)self->base.file_io + (int)((vtbl_entry*)(iVar5))[6].adj,uVar4,0,0);
    pcVar3 = &self->tiff_io;
    zero_struct_and_set_flag((uint32_t)(pcVar3));
    store_two_words_at_offset((uint32_t)(pcVar3),self->base.record->header[3],
                 self->base.record->header[4]);
    store_three_words_at_offset_0x14((uint32_t)(pcVar3),(uint32_t)(uintptr_t)self->base.file_io,uVar4,0);
    uVar2 = (uint32_t)(uintptr_t)tiff_byte_order_util_get_instance();
    iVar5 = tiff_byte_order_util_decode((TiffByteOrderUtil *)(uintptr_t)(uVar2),auStack_a);
    if (iVar5 == 1) {
      uVar1 = 1;
    }
    else {
      if (iVar5 != 2) {
        return 0;
      }
      uVar1 = 0;
    }
    set_byte_at_offset_0x20_1051b64a(pcVar3,uVar1);
    uVar2 = 1;
  }
  return uVar2;
}
