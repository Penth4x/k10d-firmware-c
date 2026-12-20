/* @k10d makernote_sig_matcher_new @ 0x1049c442
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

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
