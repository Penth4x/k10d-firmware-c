/* @k10d compare_two_struct_fields @ 0x1045bedc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"

uint32_t compare_two_struct_fields(int first_pair_ptr,int second_pair_ptr)

{
  int first_cmp_result;

  first_cmp_result = gui_point_equals((const GuiPoint *)(const void *)first_pair_ptr, (const GuiPoint *)(const void *)second_pair_ptr);
  if ((first_cmp_result != 0) &&
      (first_cmp_result = gui_size_equals((const GuiSize *)(const void *)(first_pair_ptr + 8), (const GuiSize *)(const void *)(second_pair_ptr + 8)),
       first_cmp_result != 0)) {
    return 1;
  }
  return 0;
}
