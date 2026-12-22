/* PathStrUtils (13 flat C path/string/version utility funcs, consolidated from 294_runtime_lib_fatfs_lens_update) */
#include "frv_intrinsics.h"
#include "fatfs_chunk_ops.h"
#include "globals.h"
#include "funcs.h"
#include "path_str_utils.h"
#include "runtime_lib_ops.h"
#include "fatfs_dirent_ops.h"

/* @k10d find_last_path_separator @ 0x1053eac8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Returns the offset of the last backslash or forward slash in a null-terminated string.
 * summary:
 *   Iterates through the input string, calling validate_ascii_char on each character. If
 *   the callee returns non-zero, it advances one extra character (likely handling escape
 *   sequences or multi-byte characters). The loop terminates when a path separator ('\' or
 *   '/') is found and validate_ascii_char returns 0, or when the null terminator is
 *   reached. It returns the byte offset of the current position relative to the start of
 *   the string.
 * @end */
int find_last_path_separator(char *param_1)
{
  int iVar1;
  char *pcVar2;

  pcVar2 = param_1;
  do {
    iVar1 = rt_validate_ascii_char(*pcVar2);
    if (iVar1 == 0) {
      if ((*pcVar2 == '\\') || (*pcVar2 == '/')) break;
    }
    else {
      pcVar2 = pcVar2 + 1;
      if (*pcVar2 == '\0') break;
    }
    pcVar2 = pcVar2 + 1;
  } while (*pcVar2 != '\0');
  return (int)pcVar2 - (int)param_1;
}

/* @k10d find_colon_in_string @ 0x1053eb0e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
char * find_colon_in_string(char *param_1)
{
  int iVar1;

  do {
    iVar1 = rt_validate_ascii_char(*param_1);
    if (iVar1 == 0) {
      if (*param_1 == ':') {
        return param_1;
      }
    }
    else {
      param_1 = param_1 + 1;
      if (*param_1 == '\0') {
        return (char *)0x0;
      }
    }
    param_1 = param_1 + 1;
  } while (*param_1 != '\0');
  return (char *)0x0;
}

/* @k10d validate_hex_string @ 0x1053eb4a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
uint32_t validate_hex_string(byte *param_1)
{
  bool bVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;

  iVar4 = 0;
  bVar1 = false;
  do {
    iVar4 = iVar4 + 1;
    if (0xff < iVar4) {
      return 0xffffffb2;
    }
    iVar2 = rt_validate_ascii_char(*param_1);
    if (iVar2 == 0) {
      if ((((*param_1 == 0x3a) || (*param_1 == 0x2a)) || (*param_1 == 0x3f)) ||
         (((*param_1 == 0x22 || (*param_1 == 0x3c)) || ((*param_1 == 0x3e || (*param_1 == 0x7c))))))
      {
        return 0xfffffdf8;
      }
      if (0x7f < *param_1) {
        bVar1 = true;
      }
    }
    else {
      iVar2 = validate_lens_fw_params(*param_1,param_1[1]);
      if (iVar2 != 0) {
        return 0xfffffdf8;
      }
      param_1 = param_1 + 1;
      if (*param_1 == 0) {
        return 0xfffffdf8;
      }
      bVar1 = true;
    }
    param_1 = param_1 + 1;
    if (*param_1 == 0) {
      uVar3 = 8;
      if (!bVar1) {
        uVar3 = 0;
      }
      return uVar3;
    }
  } while( true );
}

/* @k10d validate_filename_string @ 0x1053ec06
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
int validate_filename_string(char *param_1)
{
  int iVar1;
  char *pcVar2;

  pcVar2 = param_1;
  do {
    if (*pcVar2 == '\0') {
      return (int)pcVar2 - (int)param_1;
    }
    iVar1 = rt_validate_ascii_char(*pcVar2);
    if (iVar1 == 0) {
      if (((((*pcVar2 == '\\') || (*pcVar2 == '/')) || (*pcVar2 == ':')) ||
          (((*pcVar2 == '*' || (*pcVar2 == '?')) ||
           ((*pcVar2 == '\"' || ((*pcVar2 == '<' || (*pcVar2 == '>')))))))) ||
         ((*pcVar2 == '|' ||
           (((((*pcVar2 == '+' || (*pcVar2 == '=')) || (*pcVar2 == '[')) ||
             ((*pcVar2 == ']' || (*pcVar2 == '.')))) || ((*pcVar2 == ',' || (*pcVar2 == ';')))))))) {
        return -0x208;
      }
    }
    else {
      iVar1 = validate_lens_fw_params(*pcVar2,pcVar2[1]);
      if (iVar1 != 0) {
        return -0x208;
      }
      pcVar2 = pcVar2 + 1;
      if (*pcVar2 == '\0') {
        return -0x208;
      }
    }
    pcVar2 = pcVar2 + 1;
    if (0xb < (int)pcVar2 - (int)param_1) {
      return -0x4e;
    }
  } while( true );
}

/* @k10d validate_alphanumeric_string @ 0x1053ecf2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
/* Returns 0 if every byte in str is an ASCII alphanumeric (0-9, A-Z, a-z)
 * and the length is 1..8; otherwise returns an error code. */
uint32_t validate_alphanumeric_string(char *str)
{
  uint32_t ret_val;
  uint16_t str_len;
  uint16_t i;
  char c;

  if (str == (char *)0x0) {
    ret_val = 0xffffffea;
  }
  else {
    str_len = (uint16_t)count_string_bytes(str);
    if ((str_len == 0) || (8 < str_len)) {
      ret_val = 0xfffffdf8;
    }
    else {
      for (i = 0; i < str_len; i = (uint16_t)(i + 1)) {
        c = str[i];
        if ((((c < 0x30) || ((0x39 < c && (c < 0x41)))) ||
            ((0x5a < c && (c < 0x61)))) || (0x7a < c)) {
          return 0xfffffdf8;
        }
      }
      ret_val = 0;
    }
  }
  return ret_val;
}

/* @k10d build_backslash_separated_path @ 0x1053ed6c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 294 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after validate_alphanumeric_string 0x1053ecf2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int build_backslash_separated_path(int param_1,int param_2,char *param_3,uint param_4)
{
  int iVar1;
  int iVar2;
  int *piVar3;
  /* stock frame offsets 0x2e0..0x24: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    char acStack_2e0[16];
    uint8_t auStack_2d0[672];
    uint8_t* puStack_30;
    int iStack_2c;
    uint uStack_28;
  } frame_;
  iVar1 = count_string_bytes((char *)(param_1 + 1));
  if (param_4 < iVar1 + 2U) {
    iVar2 = -0x4e;
  }
  else {
    copy_null_terminated_string(param_3,(void *)(param_1 + 1));
    param_3[iVar1] = ':';
    iVar2 = iVar1 + 1;
    param_3[iVar2] = '\0';
    piVar3 = *(int **)((uint)*(ushort *)(param_1 + 10) * 8 + param_2 + 0x10);
    if (piVar3 == (int *)0x0) {
      param_3[iVar2] = '\\';
      iVar2 = iVar1 + 2;
      param_3[iVar2] = '\0';
    }
    else {
      for (; piVar3 != (int *)0x0; piVar3 = (int *)piVar3[5]) {
        iVar1 = dispatch_param2_command(param_1,piVar3,frame_.auStack_2d0);
        if (iVar1 != 0) {
          return iVar1;
        }
        frame_.puStack_30 = frame_.auStack_2d0;
        iVar1 = validate_block_sequence(frame_.auStack_2d0,piVar3[2],&frame_.uStack_28);
        if (iVar1 != 0) {
          return -0x38f;
        }
        if (param_4 < iVar2 + 2U) {
          return -0x4e;
        }
        param_3[iVar2] = '\\';
        param_3[iVar2 + 1] = '\0';
        rt_append_dot_to_buffer(frame_.auStack_2d0 + (piVar3[2] + -1) * 0x20,frame_.acStack_2e0);
        frame_.iStack_2c = count_string_bytes(frame_.acStack_2e0);
        frame_.iStack_2c = iVar2 + 1 + frame_.iStack_2c;
        if (param_4 < frame_.iStack_2c + 1U) {
          return -0x4e;
        }
        copy_string_to_buffer(param_3,frame_.acStack_2e0);
        iVar2 = frame_.iStack_2c;
      }
    }
  }
  return iVar2;
}

/* @k10d parse_delimited_token @ 0x1053ee92
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Recursively extracts a delimited token from a string, trims trailing spaces, and copies
 *   it into a buffer.
 * summary:
 *   The function uses find_last_path_separator to find a delimiter in param_1. It trims
 *   trailing spaces and handles dot-prefixed tokens specially. It calls memcpy_bytes to
 *   copy the token into a buffer managed by param_2 and updates counters in param_3 and
 *   param_4. The module context is lens firmware update, but the function itself performs
 *   generic string tokenization.
 * @end */
int parse_delimited_token(char *param_1,void *param_2,int *param_3,int *param_4)
{
  int iVar1;
  uint uVar2;
  char *pcVar3;

  if (*param_1 == '\0') {
    *param_3 = 0;
    iVar1 = 0;
    param_3 = param_4;
    goto LAB_1053ef52;
  }
  uVar2 = find_last_path_separator(param_1);
  if (param_1[uVar2] == '\0') {
    if (uVar2 != 0) {
      for (pcVar3 = param_1 + (uVar2 - 1); *pcVar3 == ' '; pcVar3 = pcVar3 + -1) {
        uVar2 = uVar2 - 1;
      }
    }
    *param_3 = 0;
    *param_4 = 0;
  }
  else {
    param_2 = (void *)parse_delimited_token(param_1 + uVar2 + 1,param_2,param_3,param_4);
  }
  if (uVar2 < 3) {
    if (uVar2 == 0) {
      return (int)param_2;
    }
    if (*param_1 != '.') goto LAB_1053ef1c;
    if (uVar2 == 1) {
      return (int)param_2;
    }
    iVar1 = *param_4;
    if (param_1[1] == '.') {
      *param_4 = iVar1 + 1;
      return (int)param_2;
    }
  }
  else {
  LAB_1053ef1c:
    iVar1 = *param_4;
  }
  if (iVar1 == 0) {
    param_2 = (void *)((int)param_2 - (uVar2 + 1));
    memcpy_bytes(param_2,param_1,uVar2);
    *(uint8_t *)(uVar2 + (int)param_2) = 0;
    iVar1 = *param_3 + 1;
  }
  else {
    iVar1 = *param_4 + -1;
    param_3 = param_4;
  }
  LAB_1053ef52:
  *param_3 = iVar1;
  return (int)param_2;
}

/* @k10d parse_and_validate_short_token @ 0x1053ef60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
uint32_t parse_and_validate_short_token(char *param_1,uint8_t *param_2,int *param_3)
{
  uint32_t uVar1;
  int iVar2;
  uint uVar3;

  if ((param_1 == (char *)0x0) || (*param_1 == '\0')) {
    uVar1 = 0xffffffea;
  }
  else {
    *param_2 = 0;
    iVar2 = (uintptr_t)(find_colon_in_string(param_1));
    *param_3 = iVar2;
    if (iVar2 == 0) {
      *param_3 = (int)param_1;
    }
    else {
      uVar3 = iVar2 - (int)param_1;
      if ((uVar3 == 0) || (8 < uVar3)) {
        return 0xffffffea;
      }
      memcpy_bytes(param_2,param_1,uVar3);
      param_2[uVar3] = 0;
      *param_3 = *param_3 + 1;
    }
    uVar3 = count_string_bytes((char *)*param_3);
    if (uVar3 < 0x207) {
      uVar1 = 0;
    }
    else {
      uVar1 = 0xffffffb2;
    }
  }
  return uVar1;
}

/* @k10d parse_dotted_version_string @ 0x1053efde
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Splits a dot-separated string into two numeric components and converts them to
 *   integers.
 * summary:
 *   The function takes a string (param_1) and splits it into two parts based on a dot
 *   separator. It uses count_string_bytes to get the string length and validate_hex_string
 *   to validate the format. It extracts the first part (up to 8 chars) and the second part
 *   (up to 3 chars) into stack buffers, then calls decode_length_prefixed_byte_stream to
 *   convert these buffers into the output parameters param_2 and param_3. Returns 0 on
 *   success or negative error codes (-0x208, -0x4e) on parse failure.
 * @end */
int parse_dotted_version_string(char *param_1,byte *param_2,byte *param_3,uint32_t *param_4)
{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  /* stock frame offsets 0x38..0x24: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_38[12];
    uint8_t auStack_2c[4];
    int iStack_28;
  } frame_;
  frame_.iStack_28 = 0;
  *param_4 = 0;
  uVar1 = count_string_bytes(param_1);
  uVar3 = 0;
  if (param_1[uVar1 - 1] == ' ') {
    iVar2 = -0x208;
  }
  else {
    iVar2 = validate_hex_string(param_1);
    if (-1 < iVar2) {
      while (uVar1 != 0) {
        if (param_1[uVar1 - 1] == '.') {
          uVar1 = uVar1 - 1;
          frame_.iStack_28 = 1;
          break;
        }
        uVar3 = uVar3 + 1;
        uVar1 = uVar1 - 1;
      }
      uVar4 = uVar3;
      if (frame_.iStack_28 == 0) {
        uVar4 = 0;
        uVar1 = uVar3;
      }
      if (uVar4 < 4) {
        if (uVar1 == 0) {
          iVar2 = -0x208;
        }
        else if (uVar1 < 9) {
          uVar3 = copy_string_with_escape(param_1,uVar1,frame_.auStack_38,8);
          if (uVar3 < uVar1) {
            iVar2 = -0x208;
          }
          else {
            if (uVar4 == 0) {
              frame_.auStack_2c[0] = 0;
              uVar1 = 0;
            }
            else if (uVar3 == 0) {
              *param_4 = 0x10;
              uVar3 = copy_string_with_escape(param_1 + uVar1 + 1,uVar4,frame_.auStack_38,8);
              frame_.auStack_2c[0] = 0;
              uVar1 = 0;
            }
            else {
              uVar1 = copy_string_with_escape(param_1 + uVar1 + 1,uVar4,frame_.auStack_2c,3);
              if (uVar1 < uVar4) {
                return -0x208;
              }
            }
            if ((uVar3 == 0) && (uVar1 == 0)) {
              iVar2 = -0x208;
            }
            else {
              rt_decode_length_prefixed_byte_stream(frame_.auStack_38,param_2);
              rt_decode_length_prefixed_byte_stream(frame_.auStack_2c,param_3);
              iVar2 = 0;
            }
          }
        }
        else {
          iVar2 = -0x4e;
        }
      }
      else {
        iVar2 = -0x4e;
      }
    }
  }
  return iVar2;
}

/* @k10d copy_string_with_escape @ 0x1053f108
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Copies a NUL-terminated string from param_1 to param_3, expanding escape sequences via
 *   validate_ascii_char.
 * summary:
 *   Iterates over the source string up to param_2 bytes or NUL. For each character, it
 *   calls validate_ascii_char; if the return is non-zero, it copies the current character
 *   and the next one (an escape pair) into the destination, otherwise it copies the single
 *   character. Spaces and dots are skipped. The destination is NUL-terminated, and the
 *   function returns the number of bytes written, bounded by param_4.
 * @end */
uint copy_string_with_escape(void *param_1,uint param_2,void *param_3,uint param_4)
{
  char cVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;

  uVar3 = 0;
  uVar4 = 0;
  do {
    if ((param_2 <= uVar4) || (cVar1 = *(char *)(uVar4 + (int)param_1), cVar1 == '\0'))
    goto LAB_1053f178;
    if ((cVar1 != ' ') && (cVar1 != '.')) {
      iVar2 = rt_validate_ascii_char(cVar1);
      if (iVar2 == 0) {
        *(char *)(uVar3 + (int)param_3) = cVar1;
        uVar3 = uVar3 + 1;
        if (param_4 <= uVar3) goto LAB_1053f178;
      }
      else {
        if (param_4 < uVar3 + 2) {
  LAB_1053f178:
          *(uint8_t *)(uVar3 + (int)param_3) = 0;
          return uVar3;
        }
        *(char *)(uVar3 + (int)param_3) = cVar1;
        uVar4 = uVar4 + 1;
        *(uint8_t *)(uVar3 + 1 + (int)param_3) = *(uint8_t *)(uVar4 + (int)param_1);
        uVar3 = uVar3 + 2;
      }
    }
    uVar4 = uVar4 + 1;
  } while( true );
}

/* @k10d format_lens_fw_info_line @ 0x1053f188
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Builds a fixed-width 11-byte display line by copying a status string and a second
 *   string into a padded buffer.
 * summary:
 *   The function writes into param_3, a 11-byte (0xb) buffer. It first checks if param_1
 *   starts with 0xe5 (decimal 229); if so, it sets param_3[0] to 5 and skips the first byte
 *   of param_1. It then copies the remainder of param_1 until a null terminator, padding
 *   with spaces (0x20) up to byte 8. It then appends the string at param_2, padding with
 *   spaces up to byte 11. This matches the '---CURRENT INFO---' and 'NOW LOADING' context
 *   of the lens_firmware_update module, likely formatting a status line for the OSDC
 *   display.
 * @end */
void format_lens_fw_info_line(char *param_1,int param_2,uint8_t *param_3)
{
  int iVar1;
  uint uVar2;

  uVar2 = 0;
  if (*param_1 == 0xe5) {
    *param_3 = 5;
    uVar2 = 1;
  }
  for (; param_1[uVar2] != '\0'; uVar2 = uVar2 + 1) {
    param_3[uVar2] = param_1[uVar2];
  }
  for (; uVar2 < 8; uVar2 = uVar2 + 1) {
    param_3[uVar2] = 0x20;
  }
  for (iVar1 = uVar2 - 8; *(char *)(iVar1 + param_2) != '\0'; iVar1 = iVar1 + 1) {
    param_3[uVar2] = *(uint8_t *)(iVar1 + param_2);
    uVar2 = uVar2 + 1;
  }
  for (; uVar2 < 0xb; uVar2 = uVar2 + 1) {
    param_3[uVar2] = 0x20;
  }
  return;
}

/* @k10d copy_lens_fw_field @ 0x1053f1f2
 * name: model (proposed by the local model from the decompile, confidence 0.92)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Copies up to 8 non-space characters from a source string into a destination buffer,
 *   null-terminates it, and maps a leading 0x05 byte to 0xe5.
 * summary:
 *   The function performs a bounded copy of a short token (max 8 chars) from param_1 into
 *   param_2, stopping at a space or the length limit, and always null-terminates the
 *   result. It returns the number of characters copied. If the first copied byte is 0x05,
 *   it is replaced with 0xe5 (-0x1b), likely normalizing a special control or status marker
 *   in lens firmware update metadata. No callees are invoked; the operation is purely in-
 *   memory string manipulation.
 * @end */
int copy_lens_fw_field(int param_1,char *param_2)
{
  int iVar1;
  int iVar2;

  iVar1 = 0;
  do {
    iVar2 = iVar1;
    if (*(char *)(iVar1 + param_1) == ' ') break;
    iVar2 = iVar1 + 1;
    param_2[iVar1] = *(char *)(iVar1 + param_1);
    iVar1 = iVar2;
  } while (iVar2 < 8);
  param_2[iVar2] = '\0';
  if (*param_2 == '\x05') {
    *param_2 = -0x1b;
  }
  return iVar2;
}

/* @k10d copy_three_char_field @ 0x1053f222
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
void copy_three_char_field(int param_1,int param_2)
{
  int iVar1;
  int iVar2;

  iVar1 = 0;
  do {
    iVar2 = iVar1;
    if (*(char *)(iVar1 + param_1 + 8) == ' ') break;
    iVar2 = iVar1 + 1;
    *(uint8_t *)(iVar1 + param_2) = *(uint8_t *)(iVar1 + param_1 + 8);
    iVar1 = iVar2;
  } while (iVar2 < 3);
  *(uint8_t *)(iVar2 + param_2) = 0;
  return;
}
