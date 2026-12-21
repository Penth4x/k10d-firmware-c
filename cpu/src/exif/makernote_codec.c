/* MakerNoteCodecBase (cls_105b57f4) + MakerNoteCodec (cls_105b5814) — 12 methods in Unit 204. */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_makernote_wrapper.h"
#include "makernote_sig_matcher.h"
#include "tiff_byte_order_util.h"
#include "tiff_ifd_walker.h"
#include "makernote_codec.h"

/* @k10d makernote_codec_base_new @ 0x1049b34c
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b57f4; returns param_1)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b57f4 (vtable 0x105b57f4, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b57f4; returns param_1
 * @end */
void makernote_codec_base_new(MakerNoteCodecBase *self)
{
  if ((self != NULL) ||
      (self = (MakerNoteCodecBase *)heap_alloc((void *)sizeof(MakerNoteCodecBase)), self != NULL)) {
    self->vtable = MAKERNOTE_CODEC_BASE_VTABLE;
  }
}

/* @k10d makernote_codec_base_delete @ 0x1049b36c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b57f4: resets the vtable and frees the object when
 *   the flag bit is set.
 * summary:
 *   Sets the object's vtable pointer to 0x105b57f4 (its own class vtable) to mark it as
 *   being destroyed. If param_2 has bit 0 set, it calls heap_free on the object pointer.
 *   This is virtual slot 1 of cls_105b57f4, which has a 4-byte object size (just the vtable
 *   pointer).
 * @end */
void makernote_codec_base_delete(MakerNoteCodecBase *self, uint flags)
{
  if (self != NULL) {
    self->vtable = MAKERNOTE_CODEC_BASE_VTABLE;
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d makernote_codec_new @ 0x1049b38c
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b5814; returns param_1)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5814 (vtable 0x105b5814, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105b5814; returns param_1
 * @end */
MakerNoteCodec *makernote_codec_new(MakerNoteCodec *self)
{
  if ((self != NULL) ||
      (self = (MakerNoteCodec *)heap_alloc((void *)sizeof(MakerNoteCodec)), self != NULL)) {
    makernote_codec_base_new((MakerNoteCodecBase *)self);
    self->vtable = MAKERNOTE_CODEC_VTABLE;
    tiff_ifd_walker_new((TiffIfdWalker *)(uintptr_t)(&self->ifd_parser_flag));
    self->tag_table = NULL;
    self->saved_endian = 1;
  }
  return self;
}

/* @k10d makernote_codec_delete @ 0x1049b3d8
 * name: verified (structural evidence: stores vtable 0x105b5814 to *this; heap_free(this) under (param_2 & 1))
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5814 (vtable 0x105b5814): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5814 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void makernote_codec_delete(MakerNoteCodec *self, uint flags)
{
  if (self != NULL) {
    self->vtable = MAKERNOTE_CODEC_VTABLE;
    tiff_ifd_walker_delete((TiffIfdWalker *)(uintptr_t)(&self->ifd_parser_flag), 2);
    makernote_codec_base_delete((MakerNoteCodecBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d makernote_codec_parse @ 0x1049b41c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets a flag in the object, calls a helper to determine a mode, dispatches to one of two
 *   handlers based on that mode, and allocates a result object if successful.
 * summary:
 *   This function is virtual slot 2 of cls_105b5814. It writes 1 to offset 4 of the object
 *   (param_1). It calls makernote_codec_detect_format twice (once with no args, once
 *   with all args) to get a status/mode value. If the mode is 1, it calls
 *   makernote_codec_parse_aoc; if 2, it calls
 *   makernote_codec_parse_pentax. If the result of the handler is non-zero,
 *   it allocates a new object via cls_105b6aa0_new and stores the handler result and
 *   param_2 in the new object. Returns the new object pointer or 0.
 * @end */
void *makernote_codec_parse(MakerNoteCodec *self, uint32_t offset, void *stream)
{
  uint32_t fmt_flag;
  uint32_t fmt;
  void *ifd = NULL;

  self->ifd_parser_flag = 1;
  fmt_flag = makernote_codec_detect_format(self, offset, stream);
  fmt = makernote_codec_detect_format(self, offset, stream);
  if (fmt == 1u) {
    ifd = makernote_codec_parse_aoc(self, (int)offset, stream);
  } else if (fmt == 2u) {
    ifd = makernote_codec_parse_pentax(self, (int)offset, stream);
  }
  if (ifd == NULL) {
    return NULL;
  }
  uint32_t *wrapper = (uint32_t *)exif_makernote_wrapper_new((ExifMakerNoteWrapper *)(uintptr_t)((cls_105b6aa0 *)0), fmt_flag == 2u);
  wrapper[1] = (uint32_t)(uintptr_t)ifd;
  wrapper[2] = offset;
  return wrapper;
}

/* @k10d makernote_codec_release_ifd @ 0x1049b48a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 204_settings_manager (unit names are model-proposed)
 * @end */
void makernote_codec_release_ifd(MakerNoteCodec *self, void *ifd_wrapper)
{
  if (ifd_wrapper != NULL) {
    uint32_t *w = (uint32_t *)ifd_wrapper;
    const vtbl_entry *vt = *(const vtbl_entry **)ifd_wrapper;
    tiff_ifd_walker_free_tree((TiffIfdWalker *)(uintptr_t)(&self->ifd_parser_flag), (int)w[1]);
    vt[1].fn((int)ifd_wrapper + (int)vt[1].adj, 3);
  }
}

/* @k10d makernote_codec_detect_format @ 0x1049b4ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 204_settings_manager (unit names are model-proposed)
 * @end */
uint32_t makernote_codec_detect_format(MakerNoteCodec *self, uint32_t offset, void *stream)
{
  uint16_t aoc_len;
  uint16_t pentax_len;
  uint16_t max_len;
  void *buf;
  const vtbl_entry *vt = *(const vtbl_entry **)stream;
  uint32_t fmt = 0;

  (void)self;
  aoc_len = *(uint16_t *)(uintptr_t)_DAT_80048fe8;
  pentax_len = *(uint16_t *)(uintptr_t)(_DAT_80048fe8 + 0xa);
  max_len = (pentax_len < aoc_len) ? aoc_len : pentax_len;
  buf = (void *)(uintptr_t)heap_alloc_2((int)(uint)max_len);

  aoc_len = *(uint16_t *)(uintptr_t)_DAT_80048fe8;
  pentax_len = *(uint16_t *)(uintptr_t)(_DAT_80048fe8 + 0xa);
  max_len = (pentax_len < aoc_len) ? aoc_len : pentax_len;
  vt[2].fn((int)stream + (int)vt[2].adj, buf, max_len, offset);

  if (makernote_sig_matcher_match_aoc((MakernoteSigMatcher *)(uintptr_t)(_DAT_80048fe8/*SDRAM*/), buf) != 0) {
    fmt = 1u;
  } else if (makernote_sig_matcher_check_header((MakernoteSigMatcher *)(uintptr_t)((int)_DAT_80048fe8/*SDRAM*/), buf) != 0) {
    fmt = 2u;
  }
  heap_free_2(buf);
  return fmt;
}

/* @k10d makernote_codec_parse_aoc @ 0x1049b54e
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on param_3, invokes helper tiff_ifd_walker_walk_ifd, and
 *   returns its result.
 * summary:
 *   The function first calls makernote_codec_push_byte_order with param_1 and a value derived
 *   from _DAT_80048fe8 and param_2. It then invokes virtual slot 6 (offset 0x34) on the
 *   object pointed to by param_3, storing the result in uVar2. It calls virtual slot 5
 *   (offset 0x2c) on param_3, then calls tiff_ifd_walker_walk_ifd with several
 *   arguments including data from param_1 and param_3. Finally, it calls virtual slot 5
 *   again with the stored result uVar2, calls makernote_codec_pop_byte_order, and returns
 *   the result of tiff_ifd_walker_walk_ifd. The specific camera subsystem is not
 *   identifiable from the available information.
 * @end */
void *makernote_codec_parse_aoc(MakerNoteCodec *self, int offset, void *stream)
{
  const vtbl_entry *vt = *(const vtbl_entry **)stream;
  uint16_t byte_order_off = *(uint16_t *)(uintptr_t)(_DAT_80048fe8 + 6);
  uint16_t ifd_off;
  uint32_t saved_base;
  int ifd;

  makernote_codec_push_byte_order(self, (uint32_t)byte_order_off + (uint32_t)offset, stream);
  saved_base = (uint32_t)vt[6].fn((int)stream + (int)vt[6].adj);
  ifd_off = *(uint16_t *)(uintptr_t)(_DAT_80048fe8 + 8);
  vt[5].fn((int)stream + (int)vt[5].adj, saved_base);
  ifd = tiff_ifd_walker_walk_ifd((TiffIfdWalker *)(uintptr_t)((char *)&self->ifd_parser_flag), (int *)4, (uint)ifd_off + (uint)offset,
      (int *)stream, (int *)self->tag_table);
  vt[5].fn((int)stream + (int)vt[5].adj, saved_base);
  makernote_codec_pop_byte_order(self, stream);
  return (void *)(uintptr_t)ifd;
}

/* @k10d makernote_codec_parse_pentax @ 0x1049b5da
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on param_3, invokes helper tiff_ifd_walker_walk_ifd, and
 *   calls another virtual method with the result.
 * summary:
 *   The function first calls makernote_codec_push_byte_order with param_1 and a computed
 *   offset from a global. It then invokes virtual slot 6 (offset 0x34) on the object
 *   pointed to by param_3, storing the result. It calls virtual slot 5 (offset 0x2c) with
 *   param_2, then calls tiff_ifd_walker_walk_ifd with several arguments including
 *   data from param_1 and the global. Finally, it calls virtual slot 5 again with the
 *   result from the first virtual call, calls makernote_codec_pop_byte_order, and returns
 *   the result of tiff_ifd_walker_walk_ifd. The specific camera subsystem is not
 *   determinable from the pseudocode and unknown callees.
 * @end */
void *makernote_codec_parse_pentax(MakerNoteCodec *self, int offset, void *stream)
{
  const vtbl_entry *vt = *(const vtbl_entry **)stream;
  uint16_t byte_order_off = *(uint16_t *)(uintptr_t)(_DAT_80048fe8 + 0x10);
  uint16_t ifd_off;
  uint32_t saved_base;
  int ifd;

  makernote_codec_push_byte_order(self, (uint32_t)byte_order_off + (uint32_t)offset, stream);
  saved_base = (uint32_t)vt[6].fn((int)stream + (int)vt[6].adj);
  ifd_off = *(uint16_t *)(uintptr_t)(_DAT_80048fe8 + 0x12);
  vt[5].fn((int)stream + (int)vt[5].adj, offset);
  ifd = tiff_ifd_walker_walk_ifd((TiffIfdWalker *)(uintptr_t)((char *)&self->ifd_parser_flag), (int *)4, (uint)ifd_off,
      (int *)stream, (int *)self->tag_table);
  vt[5].fn((int)stream + (int)vt[5].adj, saved_base);
  makernote_codec_pop_byte_order(self, stream);
  return (void *)(uintptr_t)ifd;
}

/* @k10d makernote_codec_push_byte_order @ 0x1049b668
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual methods on an object to read a state byte, process a 2-byte payload,
 *   and update a status flag based on the result.
 * summary:
 *   The function performs a virtual call on the object in param_3 at vtable offset 0x44 to
 *   retrieve a status byte, storing it at param_1 + 0xc. It then calls another virtual
 *   method at offset 0x14, passing a local 2-byte buffer and param_2. The buffer is passed
 *   to tiff_byte_order_util_decode (after a call to tiff_byte_order_util_get_instance), and the
 *   result determines whether a third virtual method (offset 0x3c) is called with argument
 *   1 or 0. The specific camera subsystem is not identifiable from the provided pseudocode
 *   and unknown callees.
 * @end */
void makernote_codec_push_byte_order(MakerNoteCodec *self, uint32_t offset, void *stream)
{
  const vtbl_entry *vt = *(const vtbl_entry **)stream;
  uint8_t marker[2];
  uint32_t matcher;
  int order;

  self->saved_endian = (uint8_t)vt[8].fn((int)stream + (int)vt[8].adj, offset, stream);
  vt[2].fn((int)stream + (int)vt[2].adj, marker, 2, offset);
  matcher = (uint32_t)(uintptr_t)tiff_byte_order_util_get_instance();
  order = tiff_byte_order_util_decode((TiffByteOrderUtil *)(uintptr_t)(matcher), marker);
  if (order == 1) {
    vt[7].fn((int)stream + (int)vt[7].adj, 1);
  } else if (order == 2) {
    vt[7].fn((int)stream + (int)vt[7].adj, 0);
  }
}

/* @k10d makernote_codec_pop_byte_order @ 0x1049b6f4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 15 of the object in param_2, passing a byte from param_1 as the
 *   argument.
 * summary:
 *   The function performs a Cfront-style virtual call on the object pointed to by param_2.
 *   It reads the vtable pointer from the object, accesses slot 15 (offset 0x3c), and
 *   applies the this-adjustment from offset 0x38. The argument passed is the byte at offset
 *   0xc of param_1. No other side effects or callees are visible.
 * @end */
void makernote_codec_pop_byte_order(MakerNoteCodec *self, void *stream)
{
  const vtbl_entry *vt = *(const vtbl_entry **)stream;
  vt[7].fn((int)stream + (int)vt[7].adj, (uint)self->saved_endian);
}

/* @k10d makernote_codec_static_init @ 0x1049b712
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 204_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls an unknown helper and stores its return value into a global variable.
 * summary:
 *   The function invokes makernote_sig_matcher_get_instance and assigns the returned value to
 *   the global variable _DAT_80048fe8. No other operations or side effects are visible in
 *   the pseudocode.
 * @end */
void makernote_codec_static_init(void)
{
  _DAT_80048fe8 = (uint32_t)(uintptr_t)makernote_sig_matcher_get_instance();
}
