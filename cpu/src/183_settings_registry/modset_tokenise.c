/* @k10d modset_tokenise @ 0x10487418
 * name: verified (ROM-verified: MODSET.TXT Parser — tokenises [TOKEN] lines)
 * unit: 183_settings_registry
 * purpose:
 *   Opens C:\MODSET.TXT (name XOR-0x29 at MODSET_FILENAME_XOR_ROM), reads [TOKEN] bracketed lines
 *   (stops at '!' or ';'), each token -> match_service_token.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs.h"
#include "modset_parser.h"

/* WARNING: Instruction at (ram,0x1048749c) overlaps instruction at (ram,0x1048749a)
    */

uint32_t modset_tokenise(uint32_t *raw_self, uint8_t *token_flags)

{
  char current_char;
  bool in_bracket;
  int bracket_start;
  char *line_buf;
  char *tok_buf;
  void *filename_buf;
  void *sd_fs;
  int fs_result;
  char *file_buf;
  char *cursor;
  int pos;
  int tok_len;
  uint32_t read_result;
  struct {   /* stock frame layout: SP-0x48 .. SP-0x8 (0x40 bytes) */
    cls_105ab468 lock_obj;      /* +0x00 */
    uint8_t _pad_20[1];         /* +0x20 */
    uint8_t zero_flags[23];     /* +0x21..+0x37: 23 MODSET token slots */
    uint32_t handle_and_len[2]; /* +0x38: [0]=line_len, [1]=file_handle */
  } _cfg_48;

  (*(int *)&_cfg_48.handle_and_len[0]) = 0;
  in_bracket = false;
  line_buf = (char *)heap_alloc_2(MODSET_LINE_BUF_SIZE);
  tok_buf = (char *)heap_alloc_2(MODSET_TOK_BUF_SIZE);
  filename_buf = (void *)heap_alloc_2(MODSET_FILENAME_LEN);
  FUN_10486a2c((uint32_t)(raw_self), (int)(MODSET_FILENAME_XOR_ROM), (int)(filename_buf), (int)(MODSET_FILENAME_LEN));
  sd_fs = sdfs_from_camera();
  cls_105ab468_new(&_cfg_48.lock_obj);
  fs_result = call_with_offset_lock_1048101c(sd_fs, filename_buf, &_cfg_48.lock_obj);
  if (fs_result == 0) {
    read_result = 0;
  }
  else {
    _cfg_48.handle_and_len[1] = 0;
    fs_result = (int)sdfs_open(sd_fs, filename_buf, 1, &_cfg_48.handle_and_len[1]);
    if (fs_result == 0) {
      read_result = 0;
    }
    else {
      file_buf = (char *)heap_alloc_2(_cfg_48.lock_obj.field_0x10 + 1);
      read_result = (uint32_t)sdfs_read(sd_fs, _cfg_48.handle_and_len[1], file_buf, _cfg_48.lock_obj.field_0x10);
      sdfs_close(sd_fs, _cfg_48.handle_and_len[1]);
      file_buf[_cfg_48.lock_obj.field_0x10] = '\0';

      for (pos = 0; pos < MODSET_TOKEN_COUNT; pos++) {
        _cfg_48.zero_flags[pos] = 0;
      }

      cursor = file_buf;
      while (fs_result = eeprom_svc_read_line(*raw_self, cursor, (int *)&_cfg_48.handle_and_len[0], line_buf), fs_result != 0) {
        pos = 0;
        current_char = *line_buf;
        while (current_char != '\0') {
          current_char = line_buf[pos];
          if (current_char == '[') {
            bracket_start = pos + 1;
            tok_len = 0;
            current_char = line_buf[bracket_start];
            while (current_char != '\0') {
              if (line_buf[bracket_start] == ']') {
                tok_buf[tok_len] = 0;
                in_bracket = true;
                tok_len = tok_len + 1;
                break;
              }
              tok_buf[tok_len] = line_buf[bracket_start];
              bracket_start = bracket_start + 1;
              tok_len = tok_len + 1;
              current_char = line_buf[bracket_start];
            }
            if (in_bracket) {
              match_service_token(raw_self, (void*)(tok_buf), token_flags);
              in_bracket = false;
            }
            pos = pos + tok_len;
          }
          else if ((current_char == '!') || (current_char == ';')) break;
          pos = pos + 1;
          current_char = line_buf[pos];
        }
        cursor = cursor + (*(int *)&_cfg_48.handle_and_len[0]);
      }
      heap_free_2((void *)file_buf);
    }
  }
  heap_free_2((void *)line_buf);
  heap_free_2((cls_105c0074 *)tok_buf);
  heap_free_2((void *)filename_buf);
  cls_105ab468_delete(&_cfg_48.lock_obj, 2);
  return read_result;
}
