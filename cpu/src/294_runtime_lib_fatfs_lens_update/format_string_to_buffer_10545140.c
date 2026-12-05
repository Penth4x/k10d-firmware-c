/* @k10d format_string_to_buffer_10545140 @ 0x10545140
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int format_string_to_buffer_10545140(uint8_t *dest_buf,char *fmt,void *arg_ptr,void *param_4)

{
  struct {
    char * pcStack_c;
    void * pvStack_8;
    void * pvStack_4;
  } _cfg_c;
  char *run_start;
  int run_len;
  uintptr_t sp;
  void **ppvStack_28;
  *(uint *)_DAT_80014a6c/*SDRAM*/ = 0;
  ppvStack_28 = &_cfg_c.pvStack_8;
  _cfg_c.pcStack_c = fmt;
  _cfg_c.pvStack_8 = arg_ptr;
  _cfg_c.pvStack_4 = param_4;
  do {
    /* one format cursor: format_value_into_buffer advances it through &_cfg_c.pcStack_c
     * (stock keeps it in the single spilled-argument slot @(r14,24)) */
    run_start = _cfg_c.pcStack_c;
    if (*_cfg_c.pcStack_c == '\0') {
      *dest_buf = 0;
      return *(uint *)_DAT_80014a6c/*SDRAM*/;
    }
    if (*_cfg_c.pcStack_c == '%') {
      run_len = format_value_into_buffer(dest_buf,&_cfg_c.pcStack_c,&ppvStack_28,0);
      _cfg_c.pcStack_c = _cfg_c.pcStack_c + 1;
    }
    else {
      do {
        _cfg_c.pcStack_c = _cfg_c.pcStack_c + 1;
        if (*_cfg_c.pcStack_c == '%') break;
      } while (*_cfg_c.pcStack_c != '\0');
      run_len = (int)_cfg_c.pcStack_c - (int)run_start;
      memcpy_bytes(dest_buf, run_start, run_len);
    }
    *(uint *)_DAT_80014a6c/*SDRAM*/ = *(uint *)_DAT_80014a6c/*SDRAM*/ + run_len;
    dest_buf = dest_buf + run_len;
  } while (true);
}
