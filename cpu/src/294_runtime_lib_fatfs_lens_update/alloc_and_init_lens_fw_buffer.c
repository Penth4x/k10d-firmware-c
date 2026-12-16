/* @k10d alloc_and_init_lens_fw_buffer @ 0x10546eea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int alloc_and_init_lens_fw_buffer(int buf_addr,int entry_count,int entry_stride,vec_ctor_fn init_fn,code *alloc_fn,int use_custom_alloc)

{
  int alloc_size;
  int i;

  if ((buf_addr == 0) || (use_custom_alloc != 0)) {
    if (buf_addr == 0) {
      alloc_size = entry_count * entry_stride + _DAT_80014a74/*SDRAM*/;
      if (alloc_fn == (code *)0x0) {
        buf_addr = heap_alloc_2(alloc_size);
      }
      else {
        buf_addr = (*alloc_fn)(alloc_size);
      }
      if (buf_addr != 0) {
        buf_addr = buf_addr + _DAT_80014a74/*SDRAM*/;
      }
      if (buf_addr == 0) {
        return 0;
      }
    }
    *(int *)(buf_addr - _DAT_80014a74/*SDRAM*/) = entry_count;
  }
  if ((init_fn != (vec_ctor_fn)0x0) && (i = 0, 0 < entry_count)) {
    do {
      ((void (*)(void *))init_fn)((void *)(buf_addr + i * entry_stride));
      i = i + 1;
    } while (i < entry_count);
  }
  return buf_addr;
}
