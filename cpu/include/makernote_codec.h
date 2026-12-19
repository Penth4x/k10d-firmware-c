/* ---------------------------------------------------------------------------
 * makernote_codec.h — MakerNoteCodecBase (cls_105b57f4, 0x04 B) and
 *                     MakerNoteCodec (cls_105b5814, 0x10 B) — 12 methods in Unit 204
 *
 * Probes and parses Pentax MakerNote IFDs:
 *   Format 1: "AOC\0" (ROM 0x105b5ac4) — offsets relative to TIFF header
 *   Format 2: "PENTAX \0"              — offsets relative to MakerNote start
 * Detects TIFF byte order ("MM" @ 0x105b5ad6 big-endian, "II" @ 0x105b5ad8
 * little-endian) and restores stream byte-order/base on exit.
 * --------------------------------------------------------------------------- */
#ifndef MAKERNOTE_CODEC_H
#define MAKERNOTE_CODEC_H

#include "frv_intrinsics.h"
#include <stddef.h>

#define MAKERNOTE_CODEC_BASE_VTABLE ((const vtbl_entry *)0x105b57f4/*ROM*/)
#define MAKERNOTE_CODEC_VTABLE      ((const vtbl_entry *)0x105b5814/*ROM*/)

typedef struct MakerNoteCodecBase {
  const vtbl_entry *vtable;          /* +0x00: VT_105b57f4                   */
} MakerNoteCodecBase;

typedef char _mn_codec_base_size_check[(sizeof(MakerNoteCodecBase) == 0x04) ? 1 : -1];

typedef struct MakerNoteCodec {
  const vtbl_entry *vtable;          /* +0x00: VT_105b5814                   */
  uint8_t           ifd_parser_flag; /* +0x04: 4B sub-object (init/free)     */
  uint8_t           _pad_05[3];      /* +0x05..+0x07                         */
  void             *tag_table;       /* +0x08: tag descriptor singleton      */
  uint8_t           saved_endian;    /* +0x0c: saved stream byte-order flag  */
  uint8_t           _pad_0d[3];      /* +0x0d..+0x0f                         */
} MakerNoteCodec;

typedef char _mn_codec_size_check[(sizeof(MakerNoteCodec) == 0x10) ? 1 : -1];
typedef char _mn_codec_off_flag_check[(offsetof(MakerNoteCodec, ifd_parser_flag) == 0x04) ? 1 : -1];
typedef char _mn_codec_off_tbl_check[(offsetof(MakerNoteCodec, tag_table) == 0x08) ? 1 : -1];
typedef char _mn_codec_off_end_check[(offsetof(MakerNoteCodec, saved_endian) == 0x0c) ? 1 : -1];

void            makernote_codec_base_new(MakerNoteCodecBase *self);
void            makernote_codec_base_delete(MakerNoteCodecBase *self, uint flags);
MakerNoteCodec *makernote_codec_new(MakerNoteCodec *self);
void            makernote_codec_delete(MakerNoteCodec *self, uint flags);
void           *makernote_codec_parse(MakerNoteCodec *self, uint32_t offset, void *stream);
void            makernote_codec_release_ifd(MakerNoteCodec *self, void *ifd_wrapper);
uint32_t        makernote_codec_detect_format(MakerNoteCodec *self, uint32_t offset, void *stream);
void           *makernote_codec_parse_aoc(MakerNoteCodec *self, int offset, void *stream);
void           *makernote_codec_parse_pentax(MakerNoteCodec *self, int offset, void *stream);
void            makernote_codec_push_byte_order(MakerNoteCodec *self, uint32_t offset, void *stream);
void            makernote_codec_pop_byte_order(MakerNoteCodec *self, void *stream);
void            makernote_codec_static_init(void);

#endif /* MAKERNOTE_CODEC_H */
