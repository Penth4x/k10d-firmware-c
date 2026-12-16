/* @k10d format_string_to_buffer_10545140 @ 0x10545140
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "../runtime_decls.h"
/* funcs.h excluded: lib911 macros (3583ef12) rewrite these function names; runtime_decls.h supplies the surface (GNU-lane) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int format_string_to_buffer_10545140(uint8_t *dest_buf,char *fmt,...)

{
  char *run_start;
  int run_len;
  void **ppvStack_28;
  *(uint *)_DAT_80014a6c/*SDRAM*/ = 0;
  ppvStack_28 = (void **)((char *)&fmt + 4);
  do {
    /* one format cursor: format_value_into_buffer advances it through &fmt
     * (stock keeps it in the single spilled-argument slot @(r14,24)) */
    run_start = fmt;
    if (*fmt == '\0') {
      *dest_buf = 0;
      return *(uint *)_DAT_80014a6c/*SDRAM*/;
    }
    if (*fmt == '%') {
      run_len = format_value_into_buffer(dest_buf,&fmt,&ppvStack_28,0);
      fmt = fmt + 1;
    }
    else {
      do {
        fmt = fmt + 1;
        if (*fmt == '%') break;
      } while (*fmt != '\0');
      run_len = (int)fmt - (int)run_start;
      memcpy_bytes(dest_buf, run_start, run_len);
    }
    *(uint *)_DAT_80014a6c/*SDRAM*/ = *(uint *)_DAT_80014a6c/*SDRAM*/ + run_len;
    dest_buf = dest_buf + run_len;
  } while (true);
}
