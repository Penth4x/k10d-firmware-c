/* ExifImageRecord / ExifPhotoInfo (6 methods in Unit 204). */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "calendar_date.h"
#include "exif_photo_info.h"

/* @k10d exif_subimage_new @ 0x1049a55e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * @end */
void exif_subimage_new(ExifSubImage *self)

{
  if ((self != (ExifSubImage *)0x0) ||
     (self = (ExifSubImage *)heap_alloc((void *)sizeof(ExifSubImage)), self != (ExifSubImage *)0x0)) {
    uint32_t *w = (uint32_t *)self;
    w[0] = 0;
    w[1] = 0;
    w[2] = 0;
    w[3] = 0;
    w[4] = 0;
    w[5] = 0;
    self->data_size = 0;
    w[7] = 0xffffffff;
    w[8] = 0xffffffff;
    *(uint16_t *)(w + 9) = 0;
    w[10] = 0xffffffff;
    w[11] = 0;
    w[12] = 0;
    self->valid = 0;
  }
  return;
}

/* @k10d exif_subimage_delete @ 0x1049a5b6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * @end */
void exif_subimage_delete(ExifSubImage *self, uint flags)

{
  if ((self != (ExifSubImage *)0x0) && ((flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d exif_image_rec_new @ 0x1049a5ce
 * name: verified (structural evidence: heap_alloc(0x1b8) when NULL; stores vtable 0x105b572c; returns param_1)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b572c (vtable 0x105b572c, 0x1b8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1b8) when NULL; stores vtable 0x105b572c; returns param_1
 * @end */
ExifImageRecord *exif_image_rec_new(ExifImageRecord *self)

{
  if ((self != (ExifImageRecord *)0x0) ||
     (self = (ExifImageRecord *)heap_alloc((void *)sizeof(ExifImageRecord)), self != (ExifImageRecord *)0x0)) {
    self->tail[1] = 0x105b572c/*ROM*/;
    self->header[0] = 0;
    self->header[1] = 0;
    self->header[2] = 0;
    self->header[3] = 0;
    self->header[4] = 0;
    get_lens_fw_update_status(self->sub_images, 4, sizeof(ExifSubImage), (vec_ctor_fn)exif_subimage_new);
    exif_photo_info_new(&self->photo_info);
    self->tail[0] = 0;
    exif_image_rec_reset(self);
  }
  return self;
}

/* @k10d exif_image_rec_delete @ 0x1049a640
 * name: verified (structural evidence: stores vtable 0x105b572c to *this; heap_free(this) under (param_2 & 1))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b572c (vtable 0x105b572c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b572c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_image_rec_delete(ExifImageRecord *self, uint flags)

{
  uint32_t *puVar1;
  uint32_t auStack_14[2];
  
  puVar1 = (uint32_t *)auStack_14;
  if (self != (ExifImageRecord *)0x0) {
    self->tail[1] = 0x105b572c/*ROM*/;
    exif_photo_info_delete(&self->photo_info, 2);
    *puVar1 = 0;
    puVar1[1] = 0;
    lens_fw_update_teardown((uint32_t)(uintptr_t)self->sub_images, 0x4, sizeof(ExifSubImage), (void *)exif_subimage_delete, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d exif_image_rec_reset @ 0x1049a69c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * @end */
void exif_image_rec_reset(ExifImageRecord *self)

{
  *(uint32_t *)((int)(uintptr_t)self + 0x14) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x18) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x1c) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x20) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x24) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x28) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x2c) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x30) = 0xffffffff;
  *(uint32_t *)((int)(uintptr_t)self + 0x34) = 0xffffffff;
  *(uint16_t *)((int)(uintptr_t)self + 0x38) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x3c) = 0xffffffff;
  *(uint32_t *)((int)(uintptr_t)self + 0x40) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x44) = 0;
  *(uint8_t *)((int)(uintptr_t)self + 0x48) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x4c) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x50) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x54) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x58) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x5c) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x60) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 100) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x68) = 0xffffffff;
  *(uint32_t *)((int)(uintptr_t)self + 0x6c) = 0xffffffff;
  *(uint16_t *)((int)(uintptr_t)self + 0x70) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x74) = 0xffffffff;
  *(uint32_t *)((int)(uintptr_t)self + 0x78) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x7c) = 0;
  *(uint8_t *)((int)(uintptr_t)self + 0x80) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x84) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x88) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x8c) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x90) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x94) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x98) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0x9c) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0xa0) = 0xffffffff;
  *(uint32_t *)((int)(uintptr_t)self + 0xa4) = 0xffffffff;
  *(uint16_t *)((int)(uintptr_t)self + 0xa8) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0xac) = 0xffffffff;
  *(uint32_t *)((int)(uintptr_t)self + 0xb0) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0xb4) = 0;
  *(uint8_t *)((int)(uintptr_t)self + 0xb8) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0xbc) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0xc0) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0xc4) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 200) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0xcc) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0xd0) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0xd4) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0xd8) = 0xffffffff;
  *(uint32_t *)((int)(uintptr_t)self + 0xdc) = 0xffffffff;
  *(uint16_t *)((int)(uintptr_t)self + 0xe0) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0xe4) = 0xffffffff;
  *(uint32_t *)((int)(uintptr_t)self + 0xe8) = 0;
  *(uint32_t *)((int)(uintptr_t)self + 0xec) = 0;
  *(uint8_t *)((int)(uintptr_t)self + 0xf0) = 0;
  exif_photo_info_reset(&self->photo_info);
  return;
}

/* @k10d exif_image_rec_is_subimage_valid @ 0x1049a7a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 204_settings_manager (unit names are model-proposed)
 * @end */
uint8_t exif_image_rec_is_subimage_valid(ExifImageRecord *self, int index)
{
  if ((index < 0) || (index > 3)) {
    return 0;
  }
  return self->sub_images[index].valid;
}

/* @k10d exif_image_rec_get_subimage @ 0x1049a7c0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 204_settings_manager (unit names are model-proposed)
 * @end */
ExifSubImage *exif_image_rec_get_subimage(ExifImageRecord *self, int index)
{
  if ((index < 0) || (index > 3)) {
    return NULL;
  }
  return &self->sub_images[index];
}

/* @k10d exif_image_rec_get_subimage_size @ 0x1049a7dc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a 4-byte field from a structure array at a given index, or 0 if the index is
 *   out of range.
 * summary:
 *   The function validates that param_2 is between 0 and 3 inclusive. If valid, it
 *   dereferences a pointer at offset (param_2 * 0x38 + 0x2c) from param_1 and returns the
 *   4-byte value. If invalid, it returns 0. No callees are invoked.
 * @end */
uint32_t exif_image_rec_get_subimage_size(ExifImageRecord *self, int index)
{
  if ((index < 0) || (index > 3)) {
    return 0;
  }
  return self->sub_images[index].data_size;
}

/* @k10d exif_photo_info_new @ 0x1049b1cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 204_settings_manager (unit names are model-proposed)
 * @end */
ExifPhotoInfo *exif_photo_info_new(ExifPhotoInfo *self)
{
  uint8_t zero_pad[16];

  if ((self != NULL) ||
      (self = (ExifPhotoInfo *)heap_alloc((void *)sizeof(ExifPhotoInfo)), self != NULL)) {
    zero_pad[3] = 0;
    zero_pad[7] = 0;
    zero_pad[11] = 0;
    zero_pad[15] = 0;
    calendar_date_new(
        (uint16_t *)&self->capture_date, (uint)_DAT_105a5c18/*ROM*/, 1, 1,
        zero_pad[3], zero_pad[7], zero_pad[11], zero_pad[15]);
    exif_photo_info_reset(self);
  }
  return self;
}

/* @k10d exif_photo_info_delete @ 0x1049b220
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 204_settings_manager (unit names are model-proposed)
 * @end */
void exif_photo_info_delete(ExifPhotoInfo *self, uint flags)
{
  if (self != NULL) {
    calendar_date_delete(&self->capture_date, 2);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d exif_photo_info_reset @ 0x1049b250
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 204_settings_manager (unit names are model-proposed)
 * @end */
void exif_photo_info_reset(ExifPhotoInfo *self)
{
  uint32_t *f = self->fields;

  f[0x00] = 0;
  f[0x12] = 0;
  f[0x13] = 0;
  f[0x06] = 0;
  f[0x0b] = 0;
  f[0x0c] = 1;
  f[0x0d] = 0;
  f[0x0e] = 1;
  f[0x0f] = 0;
  f[0x10] = 0;
  f[0x11] = 1;
  f[0x1f] = 0;
  f[0x20] = 1;
  f[0x2a] = 0;
  f[0x2b] = 0;
  f[0x02] = 0;
  f[0x03] = 0;
  f[0x04] = 0;
  f[0x05] = 0;
  f[0x07] = 0;
  f[0x14] = 0;
  f[0x15] = 0;
  f[0x16] = 0;
  f[0x24] = 0;
  f[0x25] = 0;
  f[0x1b] = 0;
  f[0x1c] = 0;
  f[0x17] = 0;
  f[0x18] = 0;
  f[0x19] = 0;
  f[0x1a] = 0;
  f[0x1d] = 0;
  f[0x1e] = 0;
  f[0x21] = 0;
  f[0x22] = 0;
  f[0x23] = 0;
  f[0x01] = 0;
  f[0x26] = 0;
  f[0x27] = 0x100;
  f[0x28] = 0;
  f[0x29] = 0;
  f[0x08] = 0;
  f[0x09] = 0;
  f[0x0a] = 0;
  f[0x2c] = 0;
}
