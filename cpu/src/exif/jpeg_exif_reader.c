/* ---------------------------------------------------------------------------
 * jpeg_exif_reader.c — JpegExifReader (vtable 0x105b5628 @+0x10, 0x54 bytes: derives ExifImageReaderBase; reads JPEG APP1 Exif\0\0 & sub-images), 17 functions (Unit 203)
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
#include "jpeg_exif_reader.h"
#include "imaging_ctx_ops.h"

/* @k10d jpeg_exif_reader_new @ 0x10498f5a
 * name: verified (structural evidence: heap_alloc(0x54) when NULL; stores vtable 0x105b5628; returns param_1)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5628 (vtable 0x105b5628, 0x54 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x54) when NULL; stores vtable 0x105b5628; returns param_1
 * @end */
JpegExifReader *jpeg_exif_reader_new(JpegExifReader *self)

{
  if ((self != (JpegExifReader *)0x0) ||
     (self = (JpegExifReader *)heap_alloc((void *)sizeof(JpegExifReader)), self != (JpegExifReader *)0x0)) {
    exif_image_reader_base_new(&self->base);
    self->base.vtable = 0x105b5628/*ROM*/;
    self->tag_parser = (void *)0x0;
    self->makernote_codec_full = (void *)0x0;
    self->makernote_codec_hdr = (void *)0x0;
    self->makernote_visitor = (void *)0x0;
    cls_105d677c_new(&self->tiff_io);
    tiff_header_reader_new((TiffHeaderReader *)(uintptr_t)(&self->ifd_walker));
    self->active_subimage = -1;
  }
  return self;
}

/* @k10d jpeg_exif_reader_delete @ 0x10498fc2
 * name: verified (structural evidence: stores vtable 0x105b5628 to *this; heap_free(this) under (param_2 & 1))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5628 (vtable 0x105b5628): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5628 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void jpeg_exif_reader_delete(JpegExifReader *self, uint flags)

{
  if (self != (JpegExifReader *)0x0) {
    self->base.vtable = 0x105b5628/*ROM*/;
    tiff_header_reader_delete((TiffHeaderReader *)(uintptr_t)(&self->ifd_walker), 2);
    cls_105d677c_delete(&self->tiff_io, 2);
    exif_image_reader_base_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d jpeg_exif_reader_reset_state @ 0x10499016
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 203_event_dispatcher (address-natural: after jpeg_exif_reader_delete 0x10498fc2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t jpeg_exif_reader_reset_state(JpegExifReader *self)

{
  self->base.chunk_size = 0x100000;
  return 1;
}

/* @k10d jpeg_exif_reader_stub_true @ 0x10499024
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 203_event_dispatcher (address-natural: after jpeg_exif_reader_delete 0x10498fc2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t jpeg_exif_reader_stub_true(void)

{
  return 1;
}

/* @k10d jpeg_exif_reader_stub_noop @ 0x10499028
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 203_event_dispatcher (address-natural: after jpeg_exif_reader_delete 0x10498fc2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t jpeg_exif_reader_stub_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d jpeg_exif_reader_read_image @ 0x1049902a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Stores an event ID in a struct and dispatches to a handler based on the event type
 *   value.
 * summary:
 *   The function writes param_2 to offset 4 of the struct pointed to by param_1. It reads a
 *   type field from the object at param_1[1]+4 and branches on its value. For types -2/-1
 *   it allocates an object and calls a virtual method; for types 0/1 and 2 it calls
 *   specific handlers (exif_image_reader_base_read_direct or exif_image_reader_base_read_chunked)
 *   after a check via exif_image_rec_is_subimage_valid. Returns a status code.
 * @end */
uint jpeg_exif_reader_read_image(JpegExifReader *self, ExifImageRecord *record)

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
    if ((iVar1 == -2) || (iVar1 == -1)) {
      iVar1 = cls_105b9724_new((cls_105b9724 *)0x0);
      uVar4 = jpeg_exif_reader_parse_app1(self, iVar1);
      (((vtbl_entry*)(self->base.vtable))[7].fn)
                ((int)(uintptr_t)self + (int)((vtbl_entry*)(self->base.vtable))[7].adj, iVar1);
    }
    else if ((iVar1 == 0) || (iVar1 == 1)) {
      cVar2 = exif_image_rec_is_subimage_valid(self->base.record, iVar1);
      if (cVar2 != '\0') {
        uVar4 = exif_image_reader_base_read_direct(&self->base, self->active_subimage);
      }
    }
    else if (iVar1 == 2) {
      cVar2 = exif_image_rec_is_subimage_valid(self->base.record, 2);
      if (cVar2 != '\0') {
        bVar3 = exif_image_reader_base_read_chunked(&self->base, self->active_subimage);
        uVar4 = (uint)bVar3;
      }
    }
    else {
      uVar4 = 0;
    }
  }
  return uVar4;
}

/* @k10d jpeg_exif_reader_parse_header @ 0x104990dc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Initializes an object at param_1 by setting a flag and storing a callback, then
 *   conditionally allocates and links a sub-object.
 * summary:
 *   Writes 0xfffffffe to offset 0x50 and param_2 to offset 4 of the object pointed to by
 *   param_1. Calls an unknown function at 0x1049a528; if it returns non-zero, allocates a
 *   new object via cls_105b9724_new and passes it to jpeg_exif_reader_parse_app1. If
 *   jpeg_exif_reader_parse_app1 succeeds (returns 0) and the new object is non-null,
 *   invokes a virtual method (slot 1) on the sub-object with argument 3. Returns the
 *   pointer to the new sub-object or 0.
 * @end */
int jpeg_exif_reader_parse_header(JpegExifReader *self, ExifImageRecord *record)

{
  int iVar1;
  int iVar2;
  
  self->active_subimage = -2;
  self->base.record = record;
  iVar2 = 0;
  iVar1 = exif_image_reader_base_is_ready(&self->base);
  if (iVar1 != 0) {
    iVar2 = cls_105b9724_new((cls_105b9724 *)0x0);
    iVar1 = jpeg_exif_reader_parse_app1(self, iVar2);
    if (iVar1 == 0) {
      if (iVar2 != 0) {
        (((vtbl_entry*)(*(int *)(iVar2 + 4)))[1].fn)(*(short *)(*(int *)(iVar2 + 4) + 8) + iVar2,3);
      }
      iVar2 = 0;
    }
  }
  return iVar2;
}

/* @k10d jpeg_exif_reader_read_stream @ 0x10499132
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * @end */
void jpeg_exif_reader_read_stream(JpegExifReader *self, int param_2)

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

/* @k10d jpeg_exif_reader_validate_subimages @ 0x1049918a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Calls three initialization helpers in sequence, passing the input parameter to the last
 *   two, and returns 1.
 * summary:
 *   The function invokes jpeg_exif_reader_check_subimage0 with no arguments, then calls
 *   jpeg_exif_reader_check_subimage1 and jpeg_exif_reader_check_subimage2, both receiving param_1.
 *   It unconditionally returns 1, suggesting a successful initialization or setup routine.
 *   The specific subsystem is not identifiable from the provided pseudocode and unknown
 *   callees.
 * @end */
uint32_t jpeg_exif_reader_validate_subimages(JpegExifReader *self)

{
  jpeg_exif_reader_check_subimage0(self);
  jpeg_exif_reader_check_subimage1(self);
  jpeg_exif_reader_check_subimage2(self);
  return 1;
}

/* @k10d jpeg_exif_reader_check_subimage0 @ 0x104991a2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Retrieves a property from an object and returns a specific flag byte if the property is
 *   valid.
 * summary:
 *   Calls exif_image_rec_get_subimage with a pointer from param_1+4 and the constant 2 to
 *   obtain a structure pointer. If the first two fields of the returned structure are non-
 *   zero, it copies a value from the object's vtable-like structure (offset 0x14) into the
 *   result structure and sets several fields (indices 6, 7, 8, 10, and 0xd) to specific
 *   values. Finally, it returns the byte at offset 0xd of the result structure.
 * @end */
uint8_t jpeg_exif_reader_check_subimage0(JpegExifReader *self)

{
  int *piVar1;
  
  piVar1 = (int *)exif_image_rec_get_subimage(self->base.record, 2);
  if ((*piVar1 != 0) && (piVar1[1] != 0)) {
    piVar1[6] = *(int *)((uintptr_t)self->base.record->header[0] + 0x14);
    piVar1[7] = 1;
    piVar1[8] = -1;
    piVar1[10] = 1;
    *(uint8_t *)(piVar1 + 0xd) = 1;
  }
  return *(uint8_t *)(piVar1 + 0xd);
}

/* @k10d jpeg_exif_reader_check_subimage1 @ 0x104991f4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * @end */
uint8_t jpeg_exif_reader_check_subimage1(JpegExifReader *self)

{
  int *piVar1;
  
  piVar1 = (int *)exif_image_rec_get_subimage(self->base.record, 1);
  if ((((*piVar1 != 0) && (piVar1[1] != 0)) && (piVar1[6] != 0)) && (piVar1[0xc] != 0)) {
    piVar1[0xc] = piVar1[0xc] + 0xc;
    piVar1[7] = 1;
    piVar1[8] = -1;
    piVar1[10] = 1;
    *(uint8_t *)(piVar1 + 0xd) = 1;
  }
  return *(uint8_t *)(piVar1 + 0xd);
}

/* @k10d jpeg_exif_reader_check_subimage2 @ 0x10499248
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * @end */
uint8_t jpeg_exif_reader_check_subimage2(JpegExifReader *self)

{
  uint32_t *puVar1;
  
  puVar1 = (uint32_t *)exif_image_rec_get_subimage(self->base.record, 0);
  if (((puVar1[6] != 0) && (puVar1[0xc] != 0)) && (puVar1[7] == 1)) {
    *puVar1 = 0xa0;
    puVar1[1] = 0x78;
    puVar1[0xc] = puVar1[0xc] + 0xc;
    puVar1[8] = 0xffffffff;
    puVar1[10] = 1;
    *(uint8_t *)(puVar1 + 0xd) = 1;
  }
  return *(uint8_t *)(puVar1 + 0xd);
}

/* @k10d jpeg_exif_reader_parse_app1 @ 0x1049929c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Validates input, initializes a struct at param_2 with a status code and byte from
 *   param_1, and calls setup helpers.
 * summary:
 *   Checks a global state via jpeg_exif_reader_match_exif_header and validates param_1 via
 *   jpeg_exif_reader_parse_tiff_header. If valid, writes 0xc to offset 0x14 of param_2 and
 *   copies a byte from param_1+0x24 to param_2+0x10. Calls
 *   exif_image_rec_reset on a pointer in param_1, then
 *   jpeg_exif_reader_walk_ifds, and finally jpeg_exif_reader_validate_subimages if the previous
 *   step succeeded. Returns the result of jpeg_exif_reader_validate_subimages or 0.
 * @end */
uint32_t jpeg_exif_reader_parse_app1(JpegExifReader *self, int param_2)

{
  int iVar1;
  uint8_t uVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  iVar1 = jpeg_exif_reader_match_exif_header(self);
  if ((iVar1 != 0) && (iVar1 = jpeg_exif_reader_parse_tiff_header(self), iVar1 != 0)) {
    *(uint32_t *)(param_2 + 0x14) = 0xc;
    uVar2 = read_byte_at_offset_0x20_1051b650(&self->tiff_io);
    *(uint8_t *)(param_2 + 0x10) = uVar2;
    exif_image_rec_reset(self->base.record);
    iVar1 = jpeg_exif_reader_walk_ifds(self, param_2);
    if (iVar1 != 0) {
      uVar3 = jpeg_exif_reader_validate_subimages(self);
    }
  }
  return uVar3;
}

/* @k10d jpeg_exif_reader_walk_ifds @ 0x104992ee
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Allocates a resource via tiff_header_reader_read_ifd0, links it into the object at
 *   param_1, and initializes it via traverse_tree_with_virtual_handlers.
 * summary:
 *   Calls get_or_create_singleton_object_10516ff2 to get a parameter, then calls
 *   tiff_header_reader_read_ifd0 with offsets from param_1. If successful, stores the
 *   result in param_2+8, updates a pointer at param_1+0x14, and calls
 *   traverse_tree_with_virtual_handlers. Finally calls jpeg_exif_reader_parse_makernote
 *   if the initialization succeeds. The specific subsystem is not identifiable from the
 *   provided callees.
 * @end */
int jpeg_exif_reader_walk_ifds(JpegExifReader *self, int param_2)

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
      jpeg_exif_reader_parse_makernote(self, param_2, iVar2);
    }
  }
  return iVar3;
}

/* @k10d jpeg_exif_reader_parse_makernote @ 0x10499358
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Performs two virtual method calls on objects retrieved from a struct, passing
 *   intermediate results as arguments.
 * summary:
 *   The function first calls find_entry_by_ushort_key with param_3 and constant 0x8769. If
 *   successful, it calls read_array_element_by_index and then find_entry_by_ushort_key
 *   again with constant 0x927c. It then executes a virtual call (slot 2) on an object
 *   pointer found at param_1+0x18 or param_1+0x1c, passing the result of the second
 *   find_entry_by_ushort_key call. If that call returns non-zero, it stores the result in
 *   param_2+0xc and performs a second virtual call (slot 2) on an object pointer at
 *   param_1+0x20, passing the stored result and a value from param_1+4. Returns 1 on
 *   success or 0 on failure.
 * @end */
uint32_t jpeg_exif_reader_parse_makernote(JpegExifReader *self, int param_2, uint32_t param_3)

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
      }
    }
  }
  return uVar3;
}

/* @k10d jpeg_exif_reader_match_exif_header @ 0x104993e2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Reads a 12-byte buffer via a virtual call and validates three specific byte pairs
 *   against constants.
 * summary:
 *   The function invokes a virtual method at offset 0x24 on an object pointed to by param_1
 *   to fill a 12-byte stack buffer. It then checks if the first two bytes are 0xff and
 *   0xd8, the next two are 0xff and 0xe1, and the following two are 0x00. It also calls an
 *   unknown function compare_byte_arrays with a pointer to 0x105b5abe. Returns 1 if all
 *   conditions are met and the callee returns 0, otherwise 0.
 * @end */
uint32_t jpeg_exif_reader_match_exif_header(JpegExifReader *self)

{
  struct {
    char cStack_14;
    char cStack_13;
    char cStack_12;
    char cStack_11;
    char cStack_10;
    char cStack_f;
    uint8_t auStack_e[6];   /* stock S0-0x14..S0-0x8 is one 0xc-byte read: FF D8 FF E1 len "Exif\0\0" */
  } _cfg_14;
  bool bVar1;
  bool bVar2;
  bool bVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  int iVar6;
  
  uVar5 = 0;
  uVar4 = *(uint32_t *)(uintptr_t)self->base.record->header[0];
  iVar6 = *(int *)self->base.file_io;
  (((vtbl_entry*)(iVar6))[6].fn)((int)(uintptr_t)self->base.file_io + (int)((vtbl_entry*)(iVar6))[6].adj,uVar4,0,0)
  ;
  iVar6 = *(int *)self->base.file_io;
  iVar6 = (((vtbl_entry*)(iVar6))[4].fn)
                    ((int)(uintptr_t)self->base.file_io + (int)((vtbl_entry*)(iVar6))[4].adj,uVar4,&_cfg_14.cStack_14,
                     0xc);
  if (iVar6 != 0) {
    bVar1 = true;
    bVar2 = true;
    bVar3 = true;
    if ((_cfg_14.cStack_14 != 0xff) || (_cfg_14.cStack_13 != 0xd8)) {
      bVar1 = false;
    }
    if ((_cfg_14.cStack_12 != 0xff) || (_cfg_14.cStack_11 != 0xe1)) {
      bVar2 = false;
    }
    if ((_cfg_14.cStack_10 == '\0') && (_cfg_14.cStack_f == '\0')) {
      bVar3 = false;
    }
    iVar6 = compare_byte_arrays(_cfg_14.auStack_e,(void *)0x105b5abe/*ROM*/,6);
    if ((((!bVar1) || (!bVar2)) || (!bVar3)) || (uVar5 = 1, iVar6 != 0)) {
      uVar5 = 0;
    }
  }
  return uVar5;
}

/* @k10d jpeg_exif_reader_parse_tiff_header @ 0x104994a2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Dispatches an event object by calling virtual methods and updating state based on a
 *   handler result.
 * summary:
 *   The function takes an object pointer, extracts a data pointer and a handler object, and
 *   invokes two virtual methods (slots 5 and 3) on the handler. If the second call returns
 *   non-zero, it initializes a state object (param_1+0x24) using data from the event, calls
 *   an unknown handler (tiff_byte_order_util_decode), and updates the state object's status
 *   based on whether the handler returned 1 or 2. The specific camera subsystem is not
 *   identifiable from the provided callees.
 * @end */
uint32_t jpeg_exif_reader_parse_tiff_header(JpegExifReader *self)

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
  (((vtbl_entry*)(iVar5))[6].fn)
            ((int)(uintptr_t)self->base.file_io + (int)((vtbl_entry*)(iVar5))[6].adj,uVar4,0xc,0);
  iVar5 = *(int *)self->base.file_io;
  iVar5 = (((vtbl_entry*)(iVar5))[4].fn)
                    ((int)(uintptr_t)self->base.file_io + (int)((vtbl_entry*)(iVar5))[4].adj,uVar4,auStack_a,2);
  if (iVar5 != 0) {
    pcVar3 = &self->tiff_io;
    zero_struct_and_set_flag((uint32_t)(pcVar3));
    store_two_words_at_offset((uint32_t)(pcVar3),self->base.record->header[3],
                 self->base.record->header[4]);
    store_three_words_at_offset_0x14((uint32_t)(pcVar3),(uint32_t)(uintptr_t)self->base.file_io,uVar4,0xc);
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
