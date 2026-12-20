/* ---------------------------------------------------------------------------
 * exif_write_subsystem.h — ExifWriteSubsystem (cls_105b6424, 0x3c bytes: EXIF/TIFF/PEF/DNG writer subsystem singleton @0x80049020), 15 functions (Unit 206)
 * --------------------------------------------------------------------------- */
#ifndef EXIF_WRITE_SUBSYSTEM_H
#define EXIF_WRITE_SUBSYSTEM_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "exif_write_task.h"
#include "exif_jpeg_packer.h"
#include "exif_jpeg_srgb_builder.h"
#include "exif_jpeg_adobergb_builder.h"
#include "pef_tiff_packer.h"
#include "pef_raw_exif_builder.h"
#include "print_im_srgb_block.h"
#include "print_im_adobergb_block.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifWriteSubsystem {
  uint32_t vtable;                         /* +0x00: 0x105b6424 (derives cls_1059e380) */
  ExifWriteTask *task;                     /* +0x04: async worker task */
  ExifJpegPacker *srgb_packer;             /* +0x08: slot 0 sRGB JPEG packer */
  ExifJpegPacker *adobergb_packer;         /* +0x0c: slot 1 AdobeRGB JPEG packer */
  PefTiffPacker *pef_packer;               /* +0x10: slot 2 PEF RAW packer */
  void *dng_packer;                        /* +0x14: slot 3 DNG RAW packer (cls_105d6574 *) */
  void *raw_packer;                        /* +0x18: slot 4 passthrough packer (cls_105b6858 *) */
  ExifJpegSrgbBuilder *srgb_builder;       /* +0x1c: sRGB EXIF IFD builder */
  ExifJpegAdobeRgbBuilder *adobergb_builder;/* +0x20: AdobeRGB EXIF IFD builder */
  void *reencode_builder;                  /* +0x24: re-encode builder (cls_105c1268 *) */
  PefRawExifBuilder *pef_builder;          /* +0x28: PEF RAW EXIF IFD builder */
  void *dng_builder;                       /* +0x2c: DNG RAW EXIF builder (cls_105d65d0 *) */
  PrintImSrgbBlock *srgb_printim;          /* +0x30: PrintIM 0300 sRGB ROM block */
  PrintImAdobeRgbBlock *adobergb_printim;  /* +0x34: PrintIM 0300 AdobeRGB ROM block */
  void *work_buf;                          /* +0x38: 0x30000-byte mempool work buffer */
} ExifWriteSubsystem;

_Static_assert(sizeof(ExifWriteSubsystem) == 0x3c, "ExifWriteSubsystem size");
_Static_assert(offsetof(ExifWriteSubsystem, task) == 0x04, "task offset");
_Static_assert(offsetof(ExifWriteSubsystem, srgb_packer) == 0x08, "srgb_packer offset");
_Static_assert(offsetof(ExifWriteSubsystem, pef_packer) == 0x10, "pef_packer offset");
_Static_assert(offsetof(ExifWriteSubsystem, srgb_builder) == 0x1c, "srgb_builder offset");
_Static_assert(offsetof(ExifWriteSubsystem, pef_builder) == 0x28, "pef_builder offset");
_Static_assert(offsetof(ExifWriteSubsystem, work_buf) == 0x38, "work_buf offset");

ExifWriteSubsystem *exif_write_subsystem_get_instance(void);
void exif_write_subsystem_init(ExifWriteSubsystem *self);
void exif_write_subsystem_start(ExifWriteSubsystem *self);
void exif_write_subsystem_stop(ExifWriteSubsystem *self);
void exif_write_subsystem_diag_stack(ExifWriteSubsystem *self);
ExifWriteTask *exif_write_subsystem_ensure_ready(ExifWriteSubsystem *self);
void exif_write_subsystem_init_jpegs(ExifWriteSubsystem *self);
uint32_t exif_write_subsystem_init_srgb(ExifWriteSubsystem *self);
uint32_t exif_write_subsystem_init_adobergb(ExifWriteSubsystem *self);
uint32_t exif_write_subsystem_init_pef(ExifWriteSubsystem *self);
uint32_t exif_write_subsystem_init_dng(ExifWriteSubsystem *self);
void exif_write_subsystem_init_raw_packer(ExifWriteSubsystem *self);
bool exif_write_subsystem_init_task(ExifWriteSubsystem *self);
ExifWriteSubsystem *exif_write_subsystem_new(ExifWriteSubsystem *self);
void exif_write_subsystem_delete(ExifWriteSubsystem *self, uint flags);

#endif /* EXIF_WRITE_SUBSYSTEM_H */
