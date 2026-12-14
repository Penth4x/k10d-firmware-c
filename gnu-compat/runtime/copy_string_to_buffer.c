/* @k10d copy_string_to_buffer @ 0x105452c0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "../runtime_decls.h"
/* funcs.h excluded: lib911 macros (3583ef12) rewrite these function names; runtime_decls.h supplies the surface (GNU-lane) */

void copy_string_to_buffer(char *dest, void *src)

{
  char ch;
  int offset;

  offset = 0;
  do {
    ch = *dest;
    dest = dest + (ch != '\0');
  } while (ch != '\0');
  do {
    ch = *(char *)(offset + (int)src);
    dest[offset] = ch;
    offset = offset + 1;
  } while (ch != '\0');
  return;
}
