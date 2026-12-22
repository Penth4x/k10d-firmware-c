/* ---------------------------------------------------------------------------
 * exif_jpeg_packer.c — ExifJpegPacker (cls_105b5bd0, 0x64 bytes: JPEG SOI+APP1 header & 2-segment output packer), 17 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "exif_mem_stream.h"
#include "exif_image_slot_table.h"
#include "exif_packer_base.h"
#include "exif_jpeg_packer.h"

/* @k10d exif_jpeg_segment_new @ 0x1049f548
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates 12 bytes from the heap if param_1 is NULL, then zeroes the first three words
 *   of the buffer.
 * summary:
 *   Takes a pointer in r4; if it is NULL, calls heap_alloc(0xc) to obtain a 12-byte block.
 *   Regardless of whether the pointer was provided or newly allocated, it writes 0 to the
 *   first three 32-bit words of the buffer. The allocated pointer is returned in r4 even
 *   though the function is typed void.
 * @end */
void exif_jpeg_segment_new(ExifJpegSegment *self)

{
  if ((self != (ExifJpegSegment *)0x0) ||
     (self = (ExifJpegSegment *)heap_alloc((void *)sizeof(ExifJpegSegment)), self != (ExifJpegSegment *)0x0)) {
    self->file_offset = 0;
    self->data_ptr = 0;
    self->byte_len = 0;
  }
  return;
}

/* @k10d exif_jpeg_segment_delete @ 0x1049f56c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void exif_jpeg_segment_delete(ExifJpegSegment *self, uint flags)

{
  if ((self != (ExifJpegSegment *)0x0) && ((flags & 1) != 0)) {
    heap_free((void *)(self));
  }
  return;
}

/* @k10d exif_jpeg_packer_new @ 0x1049f584
 * name: verified (structural evidence: heap_alloc(0x64) when NULL; stores vtable 0x105b5bd0; returns param_1)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5bd0 (vtable 0x105b5bd0, 0x64 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x64) when NULL; stores vtable 0x105b5bd0; returns param_1
 * @end */
ExifJpegPacker *exif_jpeg_packer_new(ExifJpegPacker *self)

{
  if ((self != (ExifJpegPacker *)0x0) ||
     (self = (ExifJpegPacker *)heap_alloc((void *)sizeof(ExifJpegPacker)), self != (ExifJpegPacker *)0x0)) {
    exif_packer_base_new((ExifPackerBase *)(uintptr_t)((cls_105b6358 *)self));
    self->vtable = 0x105b5bd0/*ROM*/;
    self->capture_builder = (void *)0x0;
    self->reencode_builder = (void *)0x0;
    exif_mem_stream_new((ExifMemStream *)&self->stream_vtbl);
    self->app1_len = 0;
    get_lens_fw_update_status(self->segments, 2, 0xc, (vec_ctor_fn)exif_jpeg_segment_new);
    initialize_lens_update_object(self->app1_hdr,0xc);
  }
  return self;
}

/* @k10d exif_jpeg_packer_delete @ 0x1049f5fa
 * name: verified (structural evidence: stores vtable 0x105b5bd0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5bd0 (vtable 0x105b5bd0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5bd0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_jpeg_packer_delete(ExifJpegPacker *self, uint flags)

{
  if (self != (ExifJpegPacker *)0x0) {
    self->vtable = 0x105b5bd0/*ROM*/;
    lens_fw_update_teardown((uint32_t)(uintptr_t)self->segments,0x2,0xc,(void *)exif_jpeg_segment_delete,0);
    exif_mem_stream_delete((ExifMemStream *)&self->stream_vtbl,2);
    exif_packer_base_delete((ExifPackerBase *)(uintptr_t)((int)self),0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d exif_jpeg_packer_set_buffer @ 0x1049f660
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
uint32_t exif_jpeg_packer_set_buffer(ExifJpegPacker *self, int *param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *param_2;
  self->out_buf = iVar2;
  iVar1 = param_2[1];
  self->out_cap = iVar1;
  self->stream_buf = iVar2 + 0xc;
  self->stream_cap = iVar1 + -0xc;
  exif_mem_stream_set_big_endian((ExifMemStream *)&self->stream_vtbl, (uint8_t)(1));
  return 1;
}

/* @k10d exif_jpeg_packer_init_app1_hdr @ 0x1049f692
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 58 bytes)
 * unit: 205_settings_manager (address-natural: after exif_jpeg_packer_set_buffer 0x1049f660)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_jpeg_packer_init_app1_hdr(ExifJpegPacker *self)

{
  int iVar1;
  int iVar2;
  
  self->app1_hdr[0] = 0xff;
  self->app1_hdr[1] = 0xd8;
  self->app1_hdr[2] = 0xff;
  self->app1_hdr[3] = 0xe1;
  self->app1_hdr[4] = 0;
  self->app1_hdr[5] = 0;
  iVar2 = 6;
  do {
    iVar1 = iVar2 + -1;
    self->app1_hdr[iVar1 + 6] = *(uint8_t *)(iVar2 + 0x105b5abd/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return 1;
}

/* @k10d exif_jpeg_packer_noop @ 0x1049f6cc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 205_settings_manager (address-natural: after exif_jpeg_packer_init_app1_hdr 0x1049f692)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_jpeg_packer_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d exif_jpeg_packer_pack_capture @ 0x1049f6ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
uint32_t exif_jpeg_packer_pack_capture(ExifJpegPacker *self, int *param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  
  self->capture_desc = (void *)param_2;
  puVar3 = (uint32_t *)*param_2;
  self->photo_info = (void *)puVar3;
  self->field_10 = puVar3[4];
  iVar1 = exif_jpeg_packer_build_capture(self);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry*)(self->vtable))[8].fn)
                      ((int)&self->field_00 + (int)((vtbl_entry*)(self->vtable))[8].adj);
  }
  return uVar2;
}

/* @k10d exif_jpeg_packer_pack_reencode @ 0x1049f70a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores two pointers into an object, calls a helper, and conditionally invokes a virtual
 *   method.
 * summary:
 *   The function writes param_2 to offset 8 and a value from param_2+4 to offset 0xc of the
 *   object at param_1. It copies a pointer from the second object to offset 0x10. It calls
 *   exif_jpeg_packer_build_reencode; if the result is non-zero, it performs a virtual
 *   call on the object at offset 0x1c (slot 2, based on the +0x44 offset and +0x40 this-
 *   adjustment). The return value is 0 if the helper returned 0, otherwise the result of
 *   the virtual call.
 * @end */
uint32_t exif_jpeg_packer_pack_reencode(ExifJpegPacker *self, int param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  
  self->reencode_desc = param_2;
  puVar3 = *(uint32_t **)(param_2 + 4);
  self->photo_info = (void *)puVar3;
  self->field_10 = puVar3[4];
  iVar1 = exif_jpeg_packer_build_reencode(self);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry*)(self->vtable))[8].fn)
                      ((int)&self->field_00 + (int)((vtbl_entry*)(self->vtable))[8].adj);
  }
  return uVar2;
}

/* @k10d exif_jpeg_packer_get_hdr_size @ 0x1049f748
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 205_settings_manager (address-natural: after exif_jpeg_packer_pack_reencode 0x1049f70a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int exif_jpeg_packer_get_hdr_size(ExifJpegPacker *self)

{
  return *(int *)self->capture_builder + 0xc;
}

/* @k10d exif_jpeg_packer_get_segment @ 0x1049f752
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 205_settings_manager (address-natural: after exif_jpeg_packer_get_hdr_size 0x1049f748)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
ExifJpegSegment *exif_jpeg_packer_get_segment(ExifJpegPacker *self, int index)

{
  return &self->segments[index];
}

/* @k10d exif_jpeg_packer_get_seg_count @ 0x1049f762
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 205_settings_manager (address-natural: after exif_jpeg_packer_get_hdr_size 0x1049f748)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_jpeg_packer_get_seg_count(void)

{
  return 2;
}

/* @k10d exif_jpeg_packer_build_capture @ 0x1049f766
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on a sub-object at offset 0x20 and conditionally executes
 *   follow-up handlers.
 * summary:
 *   The function first calls exif_packer_base_zero_out_buf, then dereferences a
 *   pointer at param_1+0x20 to access a vtable-like structure. It invokes a virtual
 *   function (slot at offset 0x2c) with the sub-object, a pointer at param_1+0x28, and a
 *   value from param_1+4. If the virtual call returns non-zero, it calls
 *   exif_jpeg_packer_copy_capture_segs and then exif_jpeg_packer_write_app1_hdr with a 16-bit
 *   value from param_1+0x3c. The return value is 0 or the result of
 *   exif_jpeg_packer_write_app1_hdr.
 * @end */
uint32_t exif_jpeg_packer_build_capture(ExifJpegPacker *self)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  exif_packer_base_zero_out_buf((ExifPackerBase *)(uintptr_t)((uint32_t)(uintptr_t)self));
  iVar2 = *(int *)((char *)self->capture_builder + 8);
  iVar2 = (((vtbl_entry*)(iVar2))[5].fn)
                    ((int)(uintptr_t)self->capture_builder + (int)((vtbl_entry*)(iVar2))[5].adj,(int)(uintptr_t)&self->stream_vtbl,
                     (uint32_t)(uintptr_t)self->capture_desc);
  if (iVar2 != 0) {
    exif_jpeg_packer_copy_capture_segs(self);
    uVar1 = exif_jpeg_packer_write_app1_hdr(self,self->app1_len);
  }
  return uVar1;
}

/* @k10d exif_jpeg_packer_copy_capture_segs @ 0x1049f7ac
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies two variable-length byte blocks from objects retrieved via
 *   exif_image_slot_table_get_slot into a destination buffer.
 * summary:
 *   The function calls exif_image_slot_table_get_slot with indices 1 and 0 to retrieve
 *   source objects, then copies byte arrays defined by offsets 0x18 (length), 0x2c
 *   (source), and 0x30 (destination offset) into a buffer at param_1+0x14. It subsequently
 *   calls exif_image_slot_table_get_slot with index 2 to retrieve a third object and
 *   stores its fields at offsets 0x2c and 0x18 into param_1+0x50 and 0x54, along with
 *   calculated length/offset values in other fields of param_1.
 * @end */
void exif_jpeg_packer_copy_capture_segs(ExifJpegPacker *self)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  
  iVar3 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(self->capture_desc),1);
  iVar1 = (int)self->out_buf;
  iVar6 = *(int *)(iVar3 + 0x30);
  iVar2 = *(int *)(iVar3 + 0x2c);
  iVar3 = *(int *)(iVar3 + 0x18);
  while (iVar3 != 0) {
    iVar3 = iVar3 + -1;
    *(uint8_t *)(iVar3 + iVar1 + 0xc + iVar6) = *(uint8_t *)(iVar3 + iVar2);
  }
  iVar6 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(self->capture_desc),0);
  iVar1 = (int)self->out_buf;
  iVar7 = *(int *)(iVar6 + 0x30);
  iVar2 = *(int *)(iVar6 + 0x2c);
  iVar3 = *(int *)(iVar6 + 0x18);
  while (iVar3 != 0) {
    iVar3 = iVar3 + -1;
    *(uint8_t *)(iVar3 + iVar1 + 0xc + iVar7) = *(uint8_t *)(iVar3 + iVar2);
  }
  uVar4 = *(int *)(iVar6 + 0x30) + 0xc + (*(int *)(iVar6 + 0x18) + 3U & 0xfffffffc);
  self->segments[0].file_offset = 0;
  self->segments[0].data_ptr = self->out_buf;
  uVar5 = uVar4 & 0xffff;
  self->segments[0].byte_len = uVar5;
  iVar3 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(self->capture_desc),2);
  self->segments[1].file_offset = uVar5;
  self->segments[1].data_ptr = *(uint32_t *)(iVar3 + 0x2c);
  self->segments[1].byte_len = *(uint32_t *)(iVar3 + 0x18);
  self->app1_len = (uint16_t)(uVar4 - 2);
  return;
}

/* @k10d exif_jpeg_packer_build_reencode @ 0x1049f86c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object stored at offset 0x24, then conditionally calls two
 *   helper functions if the result is non-zero.
 * summary:
 *   The function dereferences a pointer at param_1+0x24 to get an object, then calls
 *   virtual slot 6 (offset 0x34) with a this-adjusted pointer and two arguments from
 *   param_1. If the return value is non-zero, it calls exif_jpeg_packer_copy_reencode_segs and
 *   exif_jpeg_packer_write_app1_hdr, returning the latter's result; otherwise it returns 0. The
 *   specific subsystem is not identifiable from the pseudocode alone.
 * @end */
uint32_t exif_jpeg_packer_build_reencode(ExifJpegPacker *self)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)((char *)self->reencode_builder + 8);
  iVar2 = (((vtbl_entry*)(iVar2))[6].fn)
                    ((int)(uintptr_t)self->reencode_builder + (int)((vtbl_entry*)(iVar2))[6].adj,(int)(uintptr_t)&self->stream_vtbl,
                     (uint32_t)self->reencode_desc);
  uVar1 = 0;
  if (iVar2 != 0) {
    exif_jpeg_packer_copy_reencode_segs(self);
    uVar1 = exif_jpeg_packer_write_app1_hdr(self,self->app1_len);
  }
  return uVar1;
}

/* @k10d exif_jpeg_packer_copy_reencode_segs @ 0x1049f8ac
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies two byte blocks from source structures into a destination buffer and stores
 *   their sizes and pointers.
 * summary:
 *   The function reads two source pointers from param_1+0x8 (offsets 0x10 and 0x0c). For
 *   each, it reads a length (offset 0x18) and source pointer (offset 0x2c) from the source
 *   structure, then copies that many bytes to a destination calculated from param_1+0x14
 *   plus an offset (0x30). It then writes the length, source pointer, and a calculated size
 *   value into fields at param_1+0x40 through 0x54. No callees are invoked.
 * @end */
void exif_jpeg_packer_copy_reencode_segs(ExifJpegPacker *self)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar6 = *(int *)(self->reencode_desc + 0x10);
  iVar4 = (int)self->out_buf;
  iVar1 = *(int *)(iVar6 + 0x30);
  iVar5 = *(int *)(iVar6 + 0x2c);
  iVar6 = *(int *)(iVar6 + 0x18);
  while (iVar6 != 0) {
    iVar6 = iVar6 + -1;
    *(uint8_t *)(iVar6 + iVar4 + 0xc + iVar1) = *(uint8_t *)(iVar6 + iVar5);
  }
  iVar1 = (int)self->out_buf;
  iVar5 = *(int *)(self->reencode_desc + 0xc);
  iVar7 = *(int *)(iVar5 + 0x30);
  iVar4 = *(int *)(iVar5 + 0x2c);
  iVar6 = *(int *)(iVar5 + 0x18);
  while (iVar6 != 0) {
    iVar6 = iVar6 + -1;
    *(uint8_t *)(iVar6 + iVar1 + 0xc + iVar7) = *(uint8_t *)(iVar6 + iVar4);
  }
  uVar2 = *(int *)(iVar5 + 0x30) + 0xc + (*(int *)(iVar5 + 0x18) + 3U & 0xfffffffc);
  self->segments[0].file_offset = 0;
  self->segments[0].data_ptr = self->out_buf;
  uVar3 = uVar2 & 0xffff;
  self->segments[0].byte_len = uVar3;
  iVar6 = *(int *)(self->reencode_desc + 0x14);
  self->segments[1].file_offset = uVar3;
  self->segments[1].data_ptr = *(uint32_t *)(iVar6 + 0x2c);
  self->segments[1].byte_len = *(uint32_t *)(iVar6 + 0x18);
  self->app1_len = (uint16_t)(uVar2 - 2);
  return;
}

/* @k10d exif_jpeg_packer_write_app1_hdr @ 0x1049f950
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
uint32_t exif_jpeg_packer_write_app1_hdr(ExifJpegPacker *self, uint app1_len)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  
  if (app1_len < 0xf7ff) {
    self->app1_hdr[4] = (uint8_t)(app1_len >> 8);
    self->app1_hdr[5] = (uint8_t)app1_len;
    iVar1 = (int)self->out_buf;
    iVar3 = 0xc;
    do {
      iVar3 = iVar3 + -1;
      *(uint8_t *)(iVar3 + iVar1) = self->app1_hdr[iVar3];
    } while (iVar3 != 0);
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}
