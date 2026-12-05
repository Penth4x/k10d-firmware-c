/* @k10d allocate_and_init_28_byte_object @ 0x1049679a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Instruction at (ram,0x104967b6) overlaps instruction at (ram,0x104967b4)
    */

uint32_t * allocate_and_init_28_byte_object(uint32_t *obj_ptr)

{
  uint32_t helper_ret;
  int loop_count;
  int entry_idx;                  /* table entry pair index: 0, 2, 4, ... */

  if ((obj_ptr != (uint32_t *)0x0) ||
     (obj_ptr = (uint32_t *)heap_alloc((void *)0x1c), obj_ptr != (uint32_t *)0x0)) {
    cls_105a5c2c_new((cls_105a5c2c *)(obj_ptr + 1), 0);
    helper_ret = get_or_init_singleton_10491684();
    *obj_ptr = helper_ret;
    entry_idx = 0;
    loop_count = 0x2e;
    do {
      helper_ret = chain_two_helper_calls_10495db2(obj_ptr,entry_idx * _DAT_1056b224 * 4 + -0x7fffb944,0,0);
      send_param_to_80048f7c(helper_ret);
      helper_ret = chain_two_helper_calls_10495db2(obj_ptr,(entry_idx + 1) * _DAT_1056b224 * 4 + -0x7fffb944,0,0);
      send_param_to_80048f7c(helper_ret);
      loop_count = loop_count + -1;
      entry_idx = entry_idx + 2;
    } while (-1 < loop_count);
  }
  return obj_ptr;
}
