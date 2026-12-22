/* ---------------------------------------------------------------------------
 * makernote_sig_matcher.c — MakernoteSigMatcher (singleton matching Pentax "AOC\0" MakerNote header @0x105b5ac4), 5 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "camera_model_info.h"
#include "makernote_sig_matcher.h"

/* @k10d makernote_sig_matcher_get_instance @ 0x1049c3d6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

MakernoteSigMatcher *makernote_sig_matcher_get_instance(void)
{
  if (_DAT_80049004 == 0) {
    _DAT_80049004 = 1;
    makernote_sig_matcher_new((MakernoteSigMatcher *)0x80048fec);
    prepend_to_singly_linked_list((uint32_t *)0x80010560);
  }
  return (MakernoteSigMatcher *)0x80048fec;
}

/* @k10d makernote_sig_matcher_match_aoc @ 0x1049c408
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a fixed ROM address and a pointer, returning true if the helper
 *   returns zero.
 * summary:
 *   The function passes the constant address 0x105b5ac4 and the second argument to
 *   compare_null_terminated_strings. It interprets a return value of 0 as a successful or
 *   true condition. The specific role of the helper and the data at the fixed address is
 *   unknown.
 * @end */
bool makernote_sig_matcher_match_aoc(MakernoteSigMatcher *self, void *header_buf)

{
  int iVar1;
  
  (void)self;
  iVar1 = compare_null_terminated_strings((void *)0x105b5ac4/*ROM*/, header_buf);
  return iVar1 == 0;
}

/* @k10d makernote_sig_matcher_check_header @ 0x1049c426
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object and returns true if the method returns zero.
 * summary:
 *   The function dereferences the vtable pointer at offset 0x14 of the object in param_1
 *   and calls the corresponding virtual slot with param_2 as an argument. It compares the
 *   return value to zero and returns a boolean indicating success or failure. The specific
 *   role of the virtual method is unknown because the callee
 *   compare_null_terminated_strings is not named.
 * @end */
bool makernote_sig_matcher_check_header(MakernoteSigMatcher *self, void *header_buf)

{
  int iVar1;
  
  iVar1 = compare_null_terminated_strings((void *)self->pentax_str, header_buf);
  return iVar1 == 0;
}

/* @k10d makernote_sig_matcher_new @ 0x1049c442
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
MakernoteSigMatcher *makernote_sig_matcher_new(MakernoteSigMatcher *self)

{
  uint16_t new_len;
  char *src_str;
  int src_len;
  uint buf_size;
  char *buf_ptr;
  int src_addr;
  int dst_addr;
  uint8_t str_key;

  if ((self != (MakernoteSigMatcher *)0x0) ||
     (self = (MakernoteSigMatcher *)heap_alloc((void *)sizeof(MakernoteSigMatcher)), self != (MakernoteSigMatcher *)0x0)) {
    self->pentax_len = 0;
    self->pentax_hdr_len = 0;
    self->pad_0e = 0;
    self->pentax_sig_len = 0;
    self->pentax_ifd_off = 0;
    self->pentax_str = (char *)0x0;
    self->aoc_len = 4;
    self->aoc_hdr_len = 6;
    self->pad_04 = 0;
    self->aoc_sig_len = 4;
    self->aoc_ifd_off = 6;
    camera_model_info_new((int)&str_key);
    src_str = (char *)camera_model_info_get_maker_short((uint32_t)(&str_key));
    src_len = count_string_bytes(src_str);
    /* (len+1) truncated to 16 bits, +3, aligned down to 4, truncated to 16 bits */
    buf_size = (src_len + 1U & 0xffff) + 3;
    self->pentax_len = (uint16_t)buf_size & 0xfffc;
    buf_ptr = (char *)heap_alloc_2(buf_size & 0xfffc);
    self->pentax_str = buf_ptr;
    fill_byte_array(buf_ptr, 0x20, (uint)self->pentax_len);
    dst_addr = (int)(uintptr_t)self->pentax_str;
    src_addr = (uintptr_t)(camera_model_info_get_maker_short((uint32_t)(&str_key)));
    src_str = (char *)camera_model_info_get_maker_short((uint32_t)(&str_key));
    src_len = count_string_bytes(src_str);
    /* copy bytes backwards from src into dst until a null byte is reached */
    while (src_len != 0) {
      src_len = src_len + -1;
      *(uint8_t *)(src_len + dst_addr) = *(uint8_t *)(src_len + src_addr);
    }
    self->pentax_str[self->pentax_len - 1] = 0;
    new_len = (uint16_t)(self->pentax_len + 2);
    self->pentax_hdr_len = new_len;
    self->pad_0e = 0;
    self->pentax_sig_len = self->pentax_len;
    self->pentax_ifd_off = new_len;
    camera_model_info_delete(&str_key, 2);
  }
  return self;
}

/* @k10d makernote_sig_matcher_delete @ 0x1049c54e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void makernote_sig_matcher_delete(MakernoteSigMatcher *self, uint flags)

{
  if ((self != (MakernoteSigMatcher *)0x0) && (heap_free_2((cls_105c0074 *)self->pentax_str), (flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}
