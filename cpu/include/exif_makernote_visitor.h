/* ---------------------------------------------------------------------------
 * exif_makernote_visitor.h — ExifTagVisitorBase (cls_105b57dc, 0x04 B) and
 *                            ExifMakerNoteVisitor (cls_105b5834, 0x18 B)
 *                            8 methods in Unit 204
 *
 * IFD tree visitor that dispatches Pentax MakerNote tags (IFD 4, tag IDs
 * 0x0002..0x0222) into ExifPhotoInfo (+0xf4) and sub-image slot 1 of an
 * ExifImageRecord.
 * --------------------------------------------------------------------------- */
#ifndef EXIF_MAKERNOTE_VISITOR_H
#define EXIF_MAKERNOTE_VISITOR_H

#include "frv_intrinsics.h"
#include "exif_photo_info.h"
#include <stddef.h>

#define EXIF_TAG_VISITOR_BASE_VTABLE ((const vtbl_entry *)0x105b57dc/*ROM*/)
#define EXIF_MN_VISITOR_VTABLE       ((const vtbl_entry *)0x105b5834/*ROM*/)
#define EXIF_MN_VISITOR_SUB_VTABLE   ((const vtbl_entry *)0x105b5864/*ROM*/)

typedef struct ExifTagVisitorBase {
  const vtbl_entry *vtable;          /* +0x00: VT_105b57dc                   */
} ExifTagVisitorBase;

typedef char _exif_tag_vis_base_size_check[(sizeof(ExifTagVisitorBase) == 0x04) ? 1 : -1];

typedef struct ExifMakerNoteVisitor {
  const vtbl_entry *vtable;          /* +0x00: VT_105b5834                   */
  ExifImageRecord  *image_rec;       /* +0x04: target record (cls_105b9734)  */
  const vtbl_entry *sub_vtable;      /* +0x08: VT_105b5864                   */
  void             *ifd_wrapper;     /* +0x0c: active IFD wrapper            */
  ExifPhotoInfo    *photo_info;      /* +0x10: &image_rec->photo_info        */
  ExifSubImage     *thumb_subimage;  /* +0x14: &image_rec->sub_images[1]     */
} ExifMakerNoteVisitor;

typedef char _exif_mn_vis_size_check[(sizeof(ExifMakerNoteVisitor) == 0x18) ? 1 : -1];
typedef char _exif_mn_vis_off_rec_check[(offsetof(ExifMakerNoteVisitor, image_rec) == 0x04) ? 1 : -1];
typedef char _exif_mn_vis_off_sub_check[(offsetof(ExifMakerNoteVisitor, sub_vtable) == 0x08) ? 1 : -1];
typedef char _exif_mn_vis_off_ifd_check[(offsetof(ExifMakerNoteVisitor, ifd_wrapper) == 0x0c) ? 1 : -1];
typedef char _exif_mn_vis_off_info_check[(offsetof(ExifMakerNoteVisitor, photo_info) == 0x10) ? 1 : -1];
typedef char _exif_mn_vis_off_thumb_check[(offsetof(ExifMakerNoteVisitor, thumb_subimage) == 0x14) ? 1 : -1];

void                  exif_tag_visitor_base_new(ExifTagVisitorBase *self);
void                  exif_tag_visitor_base_delete(ExifTagVisitorBase *self, uint flags);
ExifMakerNoteVisitor *exif_makernote_visitor_new(ExifMakerNoteVisitor *self);
void                  exif_makernote_visitor_delete(ExifMakerNoteVisitor *self, uint flags);
void                  exif_makernote_visitor_walk(ExifMakerNoteVisitor *self, void *ifd_wrapper, ExifImageRecord *image_rec);
bool                  exif_makernote_visitor_begin_ifd(ExifMakerNoteVisitor *self);
uint32_t              exif_makernote_visitor_on_tag(ExifMakerNoteVisitor *self, uint16_t *tag_entry, int ifd_id);
uint32_t              exif_makernote_visitor_end_ifd(void);

void exif_mn_parse_preview_size(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_preview_start(ExifMakerNoteVisitor *self,void *param_2);
void exif_mn_parse_preview_len(ExifMakerNoteVisitor *self,void *param_2);
void exif_mn_parse_saturation(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_sharpness(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_contrast(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_quality(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_white_balance(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_picture_mode(ExifMakerNoteVisitor *self,uint32_t param_2);
void exif_mn_parse_picture_mode_a(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_picture_mode_b(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_picture_mode_c(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_flash_mode(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_focus_mode(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_af_point(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_drive_mode(ExifMakerNoteVisitor *self,uint32_t param_2);
void exif_mn_parse_drive_mode_a(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_drive_mode_b(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_drive_mode_c(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_drive_mode_d(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_color_space(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_preview_borders(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_lens_type(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_exposure_mode(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_tag_004d(ExifMakerNoteVisitor *self,void *param_2);
void exif_mn_parse_image_tone(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_tag_0050(ExifMakerNoteVisitor *self,int param_2);
void exif_mn_parse_tag_0222(ExifMakerNoteVisitor *self,int param_2);

#endif /* EXIF_MAKERNOTE_VISITOR_H */
