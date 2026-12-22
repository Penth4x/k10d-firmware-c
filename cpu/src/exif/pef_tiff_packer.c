/* ---------------------------------------------------------------------------
 * pef_tiff_packer.c — PefTiffPacker (cls_105b5d3c, 0x5c bytes: Pentax PEF 3-segment TIFF+preview+RAW output packer), 14 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "exif_mem_stream.h"
#include "exif_image_slot_table.h"
#include "exif_packer_base.h"
#include "pef_tiff_packer.h"

/* @k10d pef_tiff_segment_new @ 0x104a1464
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates 12 bytes from the heap if needed and zeroes the three resulting words.
 * summary:
 *   Takes a pointer in r4; if it is NULL, calls heap_alloc(0xc) to obtain 12 bytes. On
 *   success (or if the input was non-NULL), writes 0 to the first three 32-bit words of the
 *   buffer. The allocated pointer is not returned to the caller, so the result is only
 *   usable if the caller already held the pointer.
 * @end */
void pef_tiff_segment_new(PefTiffSegment *self)

{
  if ((self != (PefTiffSegment *)0x0) ||
     (self = (PefTiffSegment *)heap_alloc((void *)sizeof(PefTiffSegment)), self != (PefTiffSegment *)0x0)) {
    self->file_offset = 0;
    self->data_ptr = 0;
    self->byte_len = 0;
  }
  return;
}

/* @k10d pef_tiff_segment_delete @ 0x104a1488
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void pef_tiff_segment_delete(PefTiffSegment *self, uint flags)

{
  if ((self != (PefTiffSegment *)0x0) && ((flags & 1) != 0)) {
    heap_free((void *)(self));
  }
  return;
}

/* @k10d pef_tiff_packer_new @ 0x104a14a0
 * name: verified (structural evidence: heap_alloc(0x5c) when NULL; stores vtable 0x105b5d3c; returns param_1)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5d3c (vtable 0x105b5d3c, 0x5c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x5c) when NULL; stores vtable 0x105b5d3c; returns param_1
 * @end */
PefTiffPacker *pef_tiff_packer_new(PefTiffPacker *self)

{
  if ((self != (PefTiffPacker *)0x0) ||
     (self = (PefTiffPacker *)heap_alloc((void *)sizeof(PefTiffPacker)), self != (PefTiffPacker *)0x0)) {
    exif_packer_base_new((ExifPackerBase *)(uintptr_t)((cls_105b6358 *)self));
    self->vtable = 0x105b5d3c/*ROM*/;
    self->builder = (void *)0x0;
    exif_mem_stream_new((ExifMemStream *)&self->stream_vtbl);
    get_lens_fw_update_status(self->segments, 3, 0xc, (vec_ctor_fn)pef_tiff_segment_new);
  }
  return self;
}

/* @k10d pef_tiff_packer_delete @ 0x104a14fe
 * name: verified (structural evidence: stores vtable 0x105b5d3c to *this; heap_free(this) under (param_2 & 1))
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5d3c (vtable 0x105b5d3c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5d3c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void pef_tiff_packer_delete(PefTiffPacker *self, uint flags)

{
  if (self != (PefTiffPacker *)0x0) {
    self->vtable = 0x105b5d3c/*ROM*/;
    lens_fw_update_teardown((uint32_t)(uintptr_t)self->segments,0x3,0xc,(void *)pef_tiff_segment_delete,0);
    exif_mem_stream_delete((ExifMemStream *)&self->stream_vtbl,2);
    exif_packer_base_delete((ExifPackerBase *)(uintptr_t)((int)self),0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d pef_tiff_packer_set_buffer @ 0x104a1564
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
uint32_t pef_tiff_packer_set_buffer(PefTiffPacker *self, uint32_t *param_2)

{
  uint32_t uVar1;
  
  self->out_buf = *param_2;
  uVar1 = param_2[1];
  self->out_cap = uVar1;
  self->stream_buf = self->out_buf;
  self->stream_cap = uVar1;
  exif_mem_stream_set_big_endian((ExifMemStream *)&self->stream_vtbl, (uint8_t)(1));
  return 1;
}

/* @k10d pef_tiff_packer_init_header @ 0x104a1596
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 205_settings_manager (address-natural: after pef_tiff_packer_set_buffer 0x104a1564)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t pef_tiff_packer_init_header(void)

{
  return 1;
}

/* @k10d pef_tiff_packer_noop @ 0x104a159a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 205_settings_manager (address-natural: after pef_tiff_packer_init_header 0x104a1596)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t pef_tiff_packer_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d pef_tiff_packer_pack_capture @ 0x104a159c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
uint32_t pef_tiff_packer_pack_capture(PefTiffPacker *self, int *param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  
  self->capture_desc = (void *)param_2;
  puVar3 = (uint32_t *)*param_2;
  self->photo_info = (void *)puVar3;
  self->field_10 = puVar3[4];
  iVar1 = pef_tiff_packer_build_capture(self);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry*)(self->vtable))[8].fn)
                      ((int)&self->field_00 + (int)((vtbl_entry*)(self->vtable))[8].adj);
  }
  return uVar2;
}

/* @k10d pef_tiff_packer_pack_reencode_noop @ 0x104a15d8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 205_settings_manager (address-natural: after pef_tiff_packer_pack_capture 0x104a159c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t pef_tiff_packer_pack_reencode_noop(void)

{
  return 0;
}

/* @k10d pef_tiff_packer_get_hdr_size @ 0x104a15dc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 205_settings_manager (address-natural: after pef_tiff_packer_pack_capture 0x104a159c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t pef_tiff_packer_get_hdr_size(PefTiffPacker *self)

{
  return *(uint32_t *)self->builder;
}

/* @k10d pef_tiff_packer_get_segment @ 0x104a15e4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 205_settings_manager (address-natural: after pef_tiff_packer_get_hdr_size 0x104a15dc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
PefTiffSegment *pef_tiff_packer_get_segment(PefTiffPacker *self, int index)

{
  return &self->segments[index];
}

/* @k10d pef_tiff_packer_get_seg_count @ 0x104a15f4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 205_settings_manager (address-natural: after pef_tiff_packer_get_hdr_size 0x104a15dc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t pef_tiff_packer_get_seg_count(void)

{
  return 3;
}

/* @k10d pef_tiff_packer_build_capture @ 0x104a15f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
bool pef_tiff_packer_build_capture(PefTiffPacker *self)

{
  int iVar1;
  
  exif_packer_base_zero_out_buf((ExifPackerBase *)(uintptr_t)((uint32_t)(uintptr_t)self));
  iVar1 = *(int *)((char *)self->builder + 8);
  iVar1 = (((vtbl_entry*)(iVar1))[5].fn)
                    ((int)(uintptr_t)self->builder + (int)((vtbl_entry*)(iVar1))[5].adj,(int)(uintptr_t)&self->stream_vtbl,
                     (uint32_t)(uintptr_t)self->capture_desc);
  if (iVar1 != 0) {
    pef_tiff_packer_copy_segments(self);
  }
  return iVar1 != 0;
}

/* @k10d pef_tiff_packer_copy_segments @ 0x104a1638
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void pef_tiff_packer_copy_segments(PefTiffPacker *self)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(self->capture_desc),1);
  iVar1 = *(int *)(iVar4 + 0x30);
  iVar2 = (int)self->out_buf;
  iVar3 = *(int *)(iVar4 + 0x2c);
  iVar4 = *(int *)(iVar4 + 0x18);
  while (iVar4 != 0) {
    iVar4 = iVar4 + -1;
    *(uint8_t *)(iVar4 + iVar2 + iVar1) = *(uint8_t *)(iVar4 + iVar3);
  }
  iVar5 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(self->capture_desc),0);
  iVar1 = *(int *)(iVar5 + 0x30);
  iVar2 = (int)self->out_buf;
  iVar3 = *(int *)(iVar5 + 0x2c);
  iVar4 = *(int *)(iVar5 + 0x18);
  while (iVar4 != 0) {
    iVar4 = iVar4 + -1;
    *(uint8_t *)(iVar4 + iVar2 + iVar1) = *(uint8_t *)(iVar4 + iVar3);
  }
  iVar4 = *(int *)(iVar5 + 0x30);
  iVar1 = *(int *)(iVar5 + 0x18);
  self->segments[0].file_offset = 0;
  self->segments[0].data_ptr = self->out_buf;
  self->segments[0].byte_len = iVar4 + (iVar1 + 3U & 0xfffffffc);
  iVar4 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(self->capture_desc),3);
  self->segments[1].file_offset = *(uint32_t *)(iVar4 + 0x30);
  self->segments[1].data_ptr = *(uint32_t *)(iVar4 + 0x2c);
  self->segments[1].byte_len = *(int *)(iVar4 + 0x18) + 3U & 0xfffffffc;
  iVar4 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)(self->capture_desc),2);
  self->segments[2].file_offset = *(uint32_t *)(iVar4 + 0x30);
  self->segments[2].data_ptr = *(uint32_t *)(iVar4 + 0x2c);
  self->segments[2].byte_len = *(uint32_t *)(iVar4 + 0x18);
  return;
}
