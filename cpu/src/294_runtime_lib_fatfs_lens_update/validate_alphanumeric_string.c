/* @k10d validate_alphanumeric_string @ 0x1053ecf2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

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
