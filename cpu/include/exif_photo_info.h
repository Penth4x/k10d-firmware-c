/* ---------------------------------------------------------------------------
 * exif_photo_info.h — ExifSubImage (0x38 B), ExifPhotoInfo (0xbc B), and
 *                     ExifImageRecord (cls_105b572c, 0x1b8 B) — 6 methods in Unit 204
 *
 * Container for decoded JPEG/PEF/DNG sub-image descriptors (up to 4 planes)
 * and EXIF/MakerNote shooting metadata with embedded CalendarDate at +0xb4.
 * --------------------------------------------------------------------------- */
#ifndef EXIF_PHOTO_INFO_H
#define EXIF_PHOTO_INFO_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "calendar_date.h"
#include <stddef.h>

typedef struct ExifSubImage {
  uint8_t  header[0x18];      /* +0x00..+0x17: sub-image metadata            */
  uint32_t data_size;         /* +0x18: byte length of sub-image payload     */
  uint8_t  reserved_1c[0x18]; /* +0x1c..+0x33                                */
  uint8_t  valid;             /* +0x34: nonzero if sub-image entry populated */
  uint8_t  _pad_35[3];        /* +0x35..+0x37                                */
} ExifSubImage;

typedef char _exif_subimg_size_check[(sizeof(ExifSubImage) == 0x38) ? 1 : -1];
typedef char _exif_subimg_off_size_check[(offsetof(ExifSubImage, data_size) == 0x18) ? 1 : -1];
typedef char _exif_subimg_off_valid_check[(offsetof(ExifSubImage, valid) == 0x34) ? 1 : -1];

typedef struct ExifPhotoInfo {
  uint32_t     fields[0x2d];  /* +0x00..+0xb3: EXIF/MakerNote metadata words */
  CalendarDate capture_date;  /* +0xb4..+0xbb: DateTimeOriginal              */
} ExifPhotoInfo;

typedef char _exif_photo_info_size_check[(sizeof(ExifPhotoInfo) == 0xbc) ? 1 : -1];
typedef char _exif_photo_info_off_date_check[(offsetof(ExifPhotoInfo, capture_date) == 0xb4) ? 1 : -1];

typedef struct ExifImageRecord {
  uint32_t      header[5];      /* +0x00..+0x13: codec id, active idx, flags */
  ExifSubImage  sub_images[4];  /* +0x14..+0xf3: 4 x 0x38 B sub-image slots  */
  ExifPhotoInfo photo_info;     /* +0xf4..+0x1af: 0xbc B photo metadata      */
  uint32_t      tail[2];        /* +0x1b0..+0x1b7                            */
} ExifImageRecord;

typedef char _exif_img_rec_size_check[(sizeof(ExifImageRecord) == 0x1b8) ? 1 : -1];
typedef char _exif_img_rec_off_sub_check[(offsetof(ExifImageRecord, sub_images) == 0x14) ? 1 : -1];
typedef char _exif_img_rec_off_info_check[(offsetof(ExifImageRecord, photo_info) == 0xf4) ? 1 : -1];

uint8_t        exif_image_rec_is_subimage_valid(ExifImageRecord *self, int index);
ExifSubImage  *exif_image_rec_get_subimage(ExifImageRecord *self, int index);
uint32_t       exif_image_rec_get_subimage_size(ExifImageRecord *self, int index);
ExifPhotoInfo *exif_photo_info_new(ExifPhotoInfo *self);
void           exif_photo_info_delete(ExifPhotoInfo *self, uint flags);
void           exif_photo_info_reset(ExifPhotoInfo *self);

void exif_subimage_new(ExifSubImage *self);
void exif_subimage_delete(ExifSubImage *self, uint flags);
ExifImageRecord *exif_image_rec_new(ExifImageRecord *self);
void exif_image_rec_delete(ExifImageRecord *self, uint flags);
void exif_image_rec_reset(ExifImageRecord *self);

#endif /* EXIF_PHOTO_INFO_H */
