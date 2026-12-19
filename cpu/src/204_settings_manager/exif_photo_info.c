/* ExifImageRecord / ExifPhotoInfo (6 methods in Unit 204). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_photo_info.h"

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
    alloc_and_init_small_struct_1045c524(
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
    free_heap_if_flag_set_1045c56c(&self->capture_date, 2);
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
