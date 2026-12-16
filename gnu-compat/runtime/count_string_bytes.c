/* @k10d count_string_bytes @ 0x105452fc
 * name: model (proposed by the local model from the decompile, confidence 0.99)
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Returns the number of bytes in a null-terminated string, excluding the terminator.
 * summary:
 *   Iterates from param_1 until a null byte is found, then returns the distance from the
 *   start pointer to the null byte. No callees are invoked and no global state is modified.
 *   The lens_firmware_update module likely uses this to measure status or progress strings
 *   before display or transmission.
 * @end */
#include "frv_intrinsics.h"
#include "../runtime_decls.h"
/* funcs.h excluded: lib911 macros (3583ef12) rewrite these function names; runtime_decls.h supplies the surface (GNU-lane) */

int count_string_bytes(char *str)

{
  char *ptr;
  char *cur;

  ptr = str;
  do {
    cur = ptr;
    ptr = cur + 1;
  } while (*cur != '\0');
  return cur - str;
}
