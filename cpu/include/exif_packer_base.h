/* ---------------------------------------------------------------------------
 * exif_packer_base.h — ExifPackerBase (cls_105b6358, 0x20 bytes: abstract EXIF/TIFF multi-segment output packer base), 12 functions
 * --------------------------------------------------------------------------- */
#ifndef EXIF_PACKER_BASE_H
#define EXIF_PACKER_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifPackerBase {
  uint32_t field_00;      /* +0x00 */
  void *capture_desc;     /* +0x04: ExifImageSlotTable * */
  uint32_t reencode_desc; /* +0x08 */
  void *photo_info;       /* +0x0c: ExifPhotoInfo * */
  uint32_t file_handle;   /* +0x10 */
  void *out_buf;          /* +0x14: output buffer */
  uint32_t out_cap;       /* +0x18: output buffer capacity */
  uint32_t vtable;        /* +0x1c: 0x105b6358 */
} ExifPackerBase;

_Static_assert(sizeof(ExifPackerBase) == 0x20, "ExifPackerBase size");
_Static_assert(offsetof(ExifPackerBase, out_buf) == 0x14, "out_buf offset");
_Static_assert(offsetof(ExifPackerBase, vtable) == 0x1c, "vtable offset");

ExifPackerBase *exif_packer_base_new(ExifPackerBase *self);
void exif_packer_base_delete(ExifPackerBase *self, uint flags);
uint32_t exif_packer_base_set_buffer(void);
uint32_t exif_packer_base_init_header(void);
uint32_t exif_packer_base_noop(uint32_t param_1);
uint32_t exif_packer_base_pack_capture(void);
uint32_t exif_packer_base_pack_reencode(void);
uint32_t exif_packer_base_get_hdr_size(void);
uint exif_packer_base_write_segments(ExifPackerBase *self);
uint32_t exif_packer_base_get_segment(void);
uint32_t exif_packer_base_get_seg_count(void);
void exif_packer_base_zero_out_buf(ExifPackerBase *self);

#endif /* EXIF_PACKER_BASE_H */
