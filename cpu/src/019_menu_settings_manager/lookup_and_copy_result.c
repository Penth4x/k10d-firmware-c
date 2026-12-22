/* @k10d lookup_and_copy_result @ 0x1036c0ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 019_menu_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"

int lookup_and_copy_result(void *mode_mgr, uint32_t *dest_buf)

{
  int dispatch_ret;
  uint32_t *src_ptr;

  src_ptr = (uint32_t *)0x0;
  dispatch_ret = dispatch_event_and_return_offset((cls_10557c88_hdr *)(void *)mode_mgr, &src_ptr, 0xffffffff);
  if ((dispatch_ret == 1) && (src_ptr != (uint32_t *)0x0)) {
    copy_large_struct(dest_buf, src_ptr);
  }
  return dispatch_ret;
}
