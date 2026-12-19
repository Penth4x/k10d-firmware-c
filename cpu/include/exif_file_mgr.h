/* ---------------------------------------------------------------------------
 * exif_file_mgr.h — ExifFileMgr (cls_105b57ac, 0x30 B singleton at 0x80048fb4,
 *                   11 methods in Unit 204)
 *
 * Top-level image-file codec manager owning JPEG (cls_105b5628), PEF
 * (cls_105b5694), and DNG (cls_105d6684) codecs, their config models, two
 * MakerNoteCodec instances, ExifMakerNoteVisitor, and the async ExifFileTask.
 * --------------------------------------------------------------------------- */
#ifndef EXIF_FILE_MGR_H
#define EXIF_FILE_MGR_H

#include "frv_intrinsics.h"
#include "exif_file_task.h"
#include "makernote_codec.h"
#include "exif_makernote_visitor.h"
#include <stddef.h>

#define EXIF_FILE_MGR_VTABLE ((const vtbl_entry *)0x105b57ac/*ROM*/)

typedef struct ExifFileMgr {
  const vtbl_entry     *vtable;          /* +0x00: VT_105b57ac               */
  ExifFileTask         *task;            /* +0x04: async ExifFileTask        */
  void                 *jpeg_codec;      /* +0x08: cls_105b5628 (vt @ +0x10) */
  void                 *pef_codec;       /* +0x0c: cls_105b5694 (vt @ +0x10) */
  void                 *dng_codec;       /* +0x10: cls_105d6684 (vt @ +0x10) */
  void                 *jpeg_cfg;        /* +0x14: cls_105b55fc (vt @ +0x04) */
  void                 *pef_cfg;         /* +0x18: cls_105b5668 (vt @ +0x04) */
  void                 *dng_cfg;         /* +0x1c: cls_105d66dc (vt @ +0x04) */
  MakerNoteCodec       *mn_codec_a;      /* +0x20: MakerNoteCodec (104a93d0) */
  MakerNoteCodec       *mn_codec_b;      /* +0x24: MakerNoteCodec (10533ca8) */
  ExifMakerNoteVisitor *mn_visitor;      /* +0x28: ExifMakerNoteVisitor      */
  void                 *tag_visitor_ext; /* +0x2c: cls_1061e22c              */
} ExifFileMgr;

typedef char _exif_mgr_size_check[(sizeof(ExifFileMgr) == 0x30) ? 1 : -1];
typedef char _exif_mgr_off_task_check[(offsetof(ExifFileMgr, task) == 0x04) ? 1 : -1];
typedef char _exif_mgr_off_jpeg_check[(offsetof(ExifFileMgr, jpeg_codec) == 0x08) ? 1 : -1];
typedef char _exif_mgr_off_mn_a_check[(offsetof(ExifFileMgr, mn_codec_a) == 0x20) ? 1 : -1];
typedef char _exif_mgr_off_ext_check[(offsetof(ExifFileMgr, tag_visitor_ext) == 0x2c) ? 1 : -1];

ExifFileMgr  *exif_file_mgr_get_instance(void);
uint32_t      exif_file_mgr_init(ExifFileMgr *self);
void          exif_file_mgr_start(ExifFileMgr *self);
void          exif_file_mgr_stop(ExifFileMgr *self);
void          exif_file_mgr_dump_task_stack(ExifFileMgr *self);
ExifFileTask *exif_file_mgr_get_task(ExifFileMgr *self);
void          exif_file_mgr_init_jpeg_codec(ExifFileMgr *self);
void          exif_file_mgr_init_pef_codec(ExifFileMgr *self);
void          exif_file_mgr_init_dng_codec(ExifFileMgr *self);
ExifFileMgr  *exif_file_mgr_new(ExifFileMgr *self);
void          exif_file_mgr_delete(ExifFileMgr *self, uint flags);

#endif /* EXIF_FILE_MGR_H */
