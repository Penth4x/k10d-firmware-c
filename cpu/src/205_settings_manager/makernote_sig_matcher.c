/* ---------------------------------------------------------------------------
 * makernote_sig_matcher.c — MakernoteSigMatcher (singleton matching Pentax "AOC\0" MakerNote header @0x105b5ac4), 5 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "makernote_sig_matcher.h"

/* @k10d makernote_sig_matcher_get_instance @ 0x1049c3d6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t makernote_sig_matcher_get_instance(void)
{
  if (_DAT_80049004 == 0) {
    _DAT_80049004 = 1;
    makernote_sig_matcher_new((uint16_t *)0x80048fec);
    prepend_to_singly_linked_list((uint32_t *)0x80010560);
  }
  return 0x80048fec;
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
bool makernote_sig_matcher_match_aoc(uint32_t param_1,void *param_2)

{
  int iVar1;
  
  iVar1 = compare_null_terminated_strings((void *)0x105b5ac4/*ROM*/,param_2);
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
bool makernote_sig_matcher_check_header(int param_1,void *param_2)

{
  int iVar1;
  
  iVar1 = compare_null_terminated_strings(*(void **)(param_1 + 0x14),param_2);
  return iVar1 == 0;
}

/* @k10d makernote_sig_matcher_new @ 0x1049c442
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
uint16_t * makernote_sig_matcher_new(uint16_t *slot)

{
  short new_len;
  char *src_str;
  int src_len;
  uint buf_size;
  void *buf_ptr;
  int src_addr;
  int dst_addr;
  uint8_t str_key;

  if ((slot != (uint16_t *)0x0) ||
     (slot = (uint16_t *)heap_alloc((void *)0x18), slot != (uint16_t *)0x0)) {
    slot[5] = 0;
    slot[6] = 0;
    slot[7] = 0;
    slot[8] = 0;
    slot[9] = 0;
    *(uint32_t *)(slot + 10) = 0;
    *slot = 4;
    slot[1] = 6;
    slot[2] = 0;
    slot[3] = 4;
    slot[4] = 6;
    heap_alloc_one_byte_1045926e((int)&str_key);
    src_str = (char *)return_pentax_string_ptr((uint32_t)(&str_key));
    src_len = count_string_bytes(src_str);
    /* (len+1) truncated to 16 bits, +3, aligned down to 4, truncated to 16 bits */
    buf_size = (src_len + 1U & 0xffff) + 3;
    slot[5] = (ushort)buf_size & 0xfffc;
    buf_ptr = (void *)heap_alloc_2(buf_size & 0xfffc);
    *(void **)(slot + 10) = buf_ptr;
    fill_byte_array(buf_ptr, 0x20, (uint)(ushort)slot[5]);
    dst_addr = *(int *)(slot + 10);
    src_addr = (uintptr_t)(return_pentax_string_ptr((uint32_t)(&str_key)));
    src_str = (char *)return_pentax_string_ptr((uint32_t)(&str_key));
    src_len = count_string_bytes(src_str);
    /* copy bytes backwards from src into dst until a null byte is reached */
    while (src_len != 0) {
      src_len = src_len + -1;
      *(uint8_t *)(src_len + dst_addr) = *(uint8_t *)(src_len + src_addr);
    }
    *(uint8_t *)(((ushort)slot[5] - 1) + *(int *)(slot + 10)) = 0;
    new_len = slot[5] + 2;
    slot[6] = new_len;
    slot[7] = 0;
    slot[8] = slot[5];
    slot[9] = new_len;
    heap_free_if_flagged(&str_key, 2);
  }
  return slot;
}

/* @k10d makernote_sig_matcher_delete @ 0x1049c54e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void makernote_sig_matcher_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && (heap_free_2((cls_105c0074 *)(*(int *)(param_1 + 0x14))), (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}
